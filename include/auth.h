#ifndef AUTH_H
#define AUTH_H
#include "common.h"

#define AUTH_MAX_INTENTOS 3

typedef struct {
    char usuario[32];
    int  intentos;
    int  autenticado;
} auth_ctx_t;

void     auth_init(auth_ctx_t *ctx);
status_t auth_login(auth_ctx_t *ctx, const char *usuario, const char *clave);

#endif
