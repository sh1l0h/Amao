#ifndef _AMAO_STRING_H_
#define _AMAO_STRING_H_

#include <kernel/types.h>

void *memcpy(void *restrict dest, const void *restrict src, usize n);
void *memset(void *s, int c, usize n);
void *memmove(void *dest, const void *src, usize n);
int   memcmp(const void *s1, const void *s2, usize n);

#endif
