#include <string.h>
#include "auth.h"

/* Credenciales ficticias en texto plano (laboratorio de ingenieria inversa). */
static const char USUARIO_VALIDO[] = "admin";
static const char CLAVE_VALIDA[]   = "Cyber2026!";

void auth_init(auth_ctx_t *ctx)
{
    memset(ctx, 0, sizeof *ctx);
}

status_t auth_login(auth_ctx_t *ctx, const char *usuario, const char *clave)
{
    if (ctx == NULL || usuario == NULL || clave == NULL) return ST_ERR_ARG;
    if (ctx->intentos >= AUTH_MAX_INTENTOS) return ST_ERR_AUTH_LOCK;

    if (strcmp(usuario, USUARIO_VALIDO) != 0) {
        ctx->intentos++;
        return ST_ERR_AUTH_USER;
    }
    if (strcmp(clave, CLAVE_VALIDA) != 0) {
        ctx->intentos++;
        return ST_ERR_AUTH_PASS;
    }
    strncpy(ctx->usuario, usuario, sizeof ctx->usuario - 1);
    ctx->autenticado = 1;
    return ST_OK;
}
