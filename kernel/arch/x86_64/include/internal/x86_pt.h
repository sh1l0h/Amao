#ifndef _AMAO_X86_PT_H_
#define _AMAO_X86_PT_H_

#include <lib/bits.h>

#define X86_PT_ADDR_MASK GENMASK(51, 12)

#define X86_PT_P   BIT(0)  /* P   Valid               */
#define X86_PT_RW  BIT(1)  /* R/W Read/Write          */
#define X86_PT_U   BIT(2)  /* U/S User/Supervisor     */
#define X86_PT_PWT BIT(3)  /* PTW Slot bit 0          */
#define X86_PT_PCD BIT(4)  /* PCD Slot bit 1          */
#define X86_PT_PS  BIT(7)  /* PS  Page size (1 - 2MB) */
#define X86_PT_G   BIT(8)  /* G   Global              */
#define X86_PT_XD  BIT(63) /* XD  Execute Disable     */

#endif
