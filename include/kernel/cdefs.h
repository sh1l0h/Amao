#ifndef _AMAO_CDEFS_H_
#define _AMAO_CDEFS_H_

#define PACKED               __attribute__((packed))
#define SECTION(s)           __attribute__((section(s)))
#define USED                 __attribute__((used))
#define PRINTLIKE(fmt, args) __attribute__((format(printf, fmt, args)))

#endif
