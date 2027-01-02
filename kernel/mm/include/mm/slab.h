#ifndef _AMAO_SLAB_H_
#define _AMAO_SLAB_H_

#include <lib/align.h>
#include <lib/err.h>
#include <lib/list.h>
#include <lib/types.h>

#define SLAB_ALIGN 16

#define SLAB(type) union { struct slab slab; type *t; }

#define SLAB_INIT(s, type) {                                    \
        .slab = {                                               \
                .size = ALIGN_UP(sizeof(type), SLAB_ALIGN),     \
                .free_slabs = LIST_INIT(&(s)->slab.free_slabs), \
        },                                                      \
}

#define SLAB_ALLOC(s, out)                                    \
({                                                            \
        typeof((s)->t) *slab_out_ = (out);                    \
        void *slab_obj_;                                      \
        err_t slab_err_ = slab_alloc(&(s)->slab, &slab_obj_); \
                                                              \
        if (slab_err_ == ERR_OK)                              \
                *slab_out_ = slab_obj_;                       \
        slab_err_;                                            \
})

#define SLAB_FREE(s, ptr)                 \
({                                        \
        typeof((s)->t) slab_ptr_ = (ptr); \
        slab_free(&(s)->slab, slab_ptr_); \
})

struct free_slab {
        LIST_NODE(struct free_slab) list;
};

struct slab {
        usize size, left;
        LIST_HEAD(struct free_slab) free_slabs;
        u8 *next;
};

err_t slab_alloc(struct slab *slab, void **out);
void slab_free(struct slab *slab, void *ptr);

#endif
