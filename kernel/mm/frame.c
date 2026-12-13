#include <kernel/frame.h>

#include <arch/page_size.h>
#include <kernel/align.h>
#include <kernel/bits.h>
#include <kernel/boot.h>
#include <kernel/memmap.h>
#include <kernel/panic.h>
#include <kernel/string.h>

#define FRAMES_PER_BITMAP_PAGE (PAGE_SIZE * 8)
#define BITS_PER_WORD          (sizeof(*bitmap) * 8)

static paddr bitmap_pa;
static u64 *bitmap;
static usize bitmap_count;

static void frame_allocate_bitmap()
{
        paddr end, frame_count;
        usize frames_req;

        if (memmap_usable_end(&end))
                panic("no usable memory!");

        end = ALIGN_DOWN(end, PAGE_SIZE);

        frame_count = end >> PAGE_SHIFT;
        frames_req = ALIGN_UP(frame_count, FRAMES_PER_BITMAP_PAGE) /
                FRAMES_PER_BITMAP_PAGE;

        if (memmap_steal_frames(frames_req, &bitmap_pa))
                panic("failed to allocate memory for frame bitmap!");

        bitmap = boot_phys_to_virt(bitmap_pa);
        memset(bitmap, 0, frames_req * PAGE_SIZE);
        bitmap_count = frames_req * PAGE_SIZE / sizeof(*bitmap);
}

static void frame_mark_type_free(enum memmap_range_type type)
{
        const struct memmap_range *range;

        MEMMAP_FOR_EACH(range) {
                if (range->type != type)
                        continue;

                for (paddr pos = ALIGN_UP(range->start, PAGE_SIZE);
                     pos < ALIGN_DOWN(range->end, PAGE_SIZE);
                     pos += PAGE_SIZE) {
                        usize frame = pos >> PAGE_SHIFT;
                        usize word_ind = frame / BITS_PER_WORD;

                        BUG_ON(word_ind >= bitmap_count);
                        bitmap[word_ind] |= BIT(frame % BITS_PER_WORD);
                }

        }
}

static err_t frame_alloc_single(paddr *out)
{
        for (usize i = 0; i < bitmap_count; i++) {
                int bit;

                if (!bitmap[i])
                        continue;
                bit = __builtin_ctzll(bitmap[i]);
                bitmap[i] &= ~BIT(bit);
                *out = (i * BITS_PER_WORD + bit) * PAGE_SIZE;
                return ERR_OK;
        }
        return ERR_NOMEM;
}

static void frame_unset_ind_range(usize start, usize end)
{
        BUG_ON(end > bitmap_count * BITS_PER_WORD);
        BUG_ON(start >= end);
        for (; start < end; start++)
                bitmap[start / BITS_PER_WORD] &= ~BIT(start % BITS_PER_WORD);
}

void frame_init()
{
        frame_allocate_bitmap();
        frame_mark_type_free(MEMMAP_USABLE);
}

err_t frame_alloc(usize n, paddr *out)
{
        usize len = 0, start;

        BUG_ON(n == 0);
        if (n == 1)
                return frame_alloc_single(out);

        for (usize i = 0; i < bitmap_count; i++) {
                if (!bitmap[i]) {
                        len = 0;
                        continue;
                }

                for (usize j = 0; j < BITS_PER_WORD; j++) {
                        if (!(bitmap[i] & BIT(j))) {
                                len = 0;
                                continue;
                        }
                        if (len == 0)
                                start = i * BITS_PER_WORD + j;
                        if (++len == n) {
                                frame_unset_ind_range(start, start + len);
                                *out = start * PAGE_SIZE;
                                return ERR_OK;
                        }
                }
        }
        return ERR_NOMEM;
}

void  frame_free(paddr pa, usize n)
{
        usize ind = pa >> PAGE_SHIFT;

        BUG_ON(ind + n > bitmap_count * BITS_PER_WORD);
        for (usize i = 0; i < n; i++) {
                usize word_ind = (ind + i) / BITS_PER_WORD;
                usize bit = (ind + i) % BITS_PER_WORD;

                BUG_ON(bitmap[word_ind] & BIT(bit));
                bitmap[word_ind] |= BIT(bit);
        }
}
