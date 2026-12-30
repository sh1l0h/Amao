#include <lib/err.h>

const char *err_to_str(err_t err)
{
        switch (err) {
        case ERR_OK:
                return "ERR_OK";
        case ERR_INVAL:
                return "ERR_INVAL";
        case ERR_NOMEM:
                return "ERR_NOMEM";
        case ERR_NOTFOUND:
                return "ERR_NOTFOUND";
        }

        return "Unknown error";
}
