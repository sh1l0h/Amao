#ifndef _AMAO_BITS_H_
#define _AMAO_BITS_H_

#include <lib/const.h>

#define BIT(n) (UL(1) << (n))

#define GENMASK(hi, lo) ((~UL(0) >> (63 - (hi))) & (~UL(0) << (lo)))

#endif
