#include <stdio.h>
#include <time.h>
#include "logger.h"

static FILE *g_log = NULL;

const char *status_str(status_t s)
{
    switch (s) {
    case ST_OK:            return "OK";
    case ST_ERR_ARG:       return "argumento invalido";
    case ST_ERR_AUTH_USER: return "usuario incorrecto";
    case ST_ERR_AUTH_PASS: return "clave incorrecta";
    case ST_ERR_AUTH_LOCK: return "cuenta bloqueada";
    case ST_ERR_PESO:      return "peso fuera de rango";
    case ST_ERR_DIST:      return "distancia fuera de rango";
    case ST_ERR_CATEGORIA: return "categoria invalida";
    case ST_ERR_IO_OPEN:   return "no se pudo abrir el archivo";
    case ST_ERR_IO_READ:   return "error de lectura";
    case ST_ERR_IO_WRITE:  return "error de escritura";
    default:               return "estado desconocido";
    }
}

status_t logger_init(const char *path)
{
    if (path == NULL) return ST_ERR_ARG;
    g_log = fopen(path, "a");
    if (g_log == NULL) return ST_ERR_IO_OPEN;
    return ST_OK;
}

void logger_log(log_level_t lvl, const char *modulo, status_t code, const char *msg)
{
    static const char *const nombres[] = { "INFO", "WARN", "ERROR" };
    char ts[32];
    time_t t = time(NULL);
    struct tm *tm = localtime(&t);

    if (g_log == NULL) return;
    if (tm == NULL || strftime(ts, sizeof ts, "%Y-%m-%d %H:%M:%S", tm) == 0)
        snprintf(ts, sizeof ts, "?");
    fprintf(g_log, "[%s] [%s] [%s] code=%d %s\n", ts, nombres[lvl], modulo, (int)code, msg);
    fflush(g_log);
}

void logger_close(void)
{
    if (g_log != NULL) {
        fclose(g_log);
        g_log = NULL;
    }
}
