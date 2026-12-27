#ifndef _AMAO_ERR_H_
#define _AMAO_ERR_H_

#include <lib/types.h>

enum [[nodiscard]] err : u32 {
        ERR_OK = 0,   /* No errors: All good */
        ERR_INVAL,    /* Bad argument: Fix the call */
        ERR_NOMEM,    /* Memory allocation failed */
        ERR_NOTFOUND, /* Some element was not found */
};

typedef enum err err_t;

#define TRY(expr)                    \
        do {                         \
                err_t res_ = (expr); \
                if (res_)            \
                        return res_; \
        } while (0)

#define TRY_GOTO(res, expr, label)   \
        do {                         \
                err_t res_ = (expr); \
                (res) = res_;        \
                if (res_)            \
                        goto label;  \
        } while (0)

const char *err_to_str(err_t err);

#endif
