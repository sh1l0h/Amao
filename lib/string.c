#include <kernel/string.h>

void *memcpy(void *restrict dest, const void *restrict src, usize n)
{
        u8 *d = dest;
        const u8 *s = src;

        while (n--)
                *d++ = *s++;
        return dest;
}

void *memset(void *s, int c, usize n)
{
        u8 *tmp = s;

        while (n--)
                *tmp++ = (u8)c;
        return s;
}

void *memmove(void *dest, const void *src, usize n)
{
        u8 *d = dest;
        const u8 *s = src;

        if (d == s)
                return dest;

        if ((uptr)d > (uptr)s)
                while (n--)
                        d[n] = s[n];
        else
                while (n--)
                        *d++ = *s++;
        return dest;
}

int memcmp(const void *s1, const void *s2, usize n)
{
        const u8 *ptr1 = s1, *ptr2 = s2;

        while (n--) {
                u8 tmp1 = *ptr1++, tmp2 = *ptr2++;

                if (tmp1 != tmp2)
                        return tmp1 > tmp2 ? 1 : -1;
        }
        return 0;
}
