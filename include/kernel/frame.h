#ifndef _AMAO_FRAME_H_
#define _AMAO_FRAME_H_

#include <kernel/err.h>
#include <kernel/types.h>

void frame_init();

err_t frame_alloc(usize n, paddr *out);
void  frame_free(paddr pa, usize n);

#endif
