#ifndef _AMAO_CONST_H
#define _AMAO_CONST_H

#ifdef __ASSEMBLER__
#define UL(x) x
#else
#define UL(x) x##UL
#endif

#endif
