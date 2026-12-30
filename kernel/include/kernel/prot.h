#ifndef _AMAO_PROT_H_
#define _AMAO_PROT_H_

#include <lib/bits.h>
#include <lib/types.h>

enum mem_prot : u32 {
        MEM_PROT_READ  = BIT(0),
        MEM_PROT_WRITE = BIT(1),
        MEM_PROT_EXEC  = BIT(2),
};

enum mem_attr : u32 {
        MEM_ATTR_NORMAL,
        MEM_ATTR_WC,
        MEM_ATTR_DEVICE,
};

#endif
