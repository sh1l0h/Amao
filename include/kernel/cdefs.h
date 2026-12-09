#ifndef _AMAO_CDEFS_H_
#define _AMAO_CDEFS_H_

#define PRINTLIKE(fmt, args) \
        __attribute__((format(printf, fmt, args)))

#endif
