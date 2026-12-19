#ifndef _AMAO_ALIGN_H_
#define _AMAO_ALIGN_H_

#define ALIGN_DOWN(x, a)                      \
({                                            \
        typeof(x) align_down_x_ = (x);        \
        typeof(a) align_down_a_ = (a);        \
        align_down_x_ & ~(align_down_a_ - 1); \
})

#define ALIGN_UP(x, a)                                          \
({                                                              \
        typeof(x) align_up_x_ = (x);                            \
        typeof(a) align_up_a_ = (a);                            \
        ALIGN_DOWN(align_up_x_ + align_up_a_ - 1, align_up_a_); \
})

#define IS_ALIGNED(x, a)                            \
(}                                                  \
        typeof(x) is_aligned_x_ (x);                \
        typeof(a) is_aligned_a_ (a);                \
        (is_aligned_x_ & (is_aligned_a_ - 1)) == 0; \
})

#endif
