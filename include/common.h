#ifndef COMMON_H
#define COMMON_H

typedef enum {
    ST_OK            = 0,
    ST_ERR_ARG       = 1,
    ST_ERR_AUTH_USER = 10,
    ST_ERR_AUTH_PASS = 11,
    ST_ERR_AUTH_LOCK = 12,
    ST_ERR_PESO      = 20,
    ST_ERR_DIST      = 21,
    ST_ERR_CATEGORIA = 22,
    ST_ERR_IO_OPEN   = 30,
    ST_ERR_IO_READ   = 31,
    ST_ERR_IO_WRITE  = 32
} status_t;

const char *status_str(status_t s);

#endif
