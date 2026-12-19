#ifndef _AMAO_MINMAX_H_
#define _AMAO_MINMAX_H_

#define MAX(a, b)                          \
({                                         \
        typeof(a) max_a_ = (a);            \
        typeof(b) max_b_ = (b);            \
        max_a_ > max_b_ ? max_a_ : max_b_; \
})

#define MIN(a, b)                          \
({                                         \
        typeof(a) max_a_ = (a);            \
        typeof(b) max_b_ = (b);            \
        max_a_ < max_b_ ? max_a_ : max_b_; \
})

#endif
