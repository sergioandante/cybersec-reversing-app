#include <stdio.h>
#include "storage.h"

status_t storage_guardar_reporte(const char *path, const char *usuario,
                                 const tarifa_in_t *in, const tarifa_out_t *out)
{
    FILE *f;
    int rc;

    if (path == NULL || usuario == NULL || in == NULL || out == NULL) return ST_ERR_ARG;
    f = fopen(path, "w");
    if (f == NULL) return ST_ERR_IO_OPEN;

    rc = fprintf(f,
        "REPORTE DE TARIFA\n"
        "usuario=%s\n"
        "peso_g=%u\n"
        "distancia_km=%u\n"
        "categoria=%s\n"
        "base_peso_c=%lld\n"
        "costo_dist_c=%lld\n"
        "recargo_c=%lld\n"
        "descuento_c=%lld\n"
        "total_c=%lld\n",
        usuario, (unsigned)in->peso_g, (unsigned)in->distancia_km,
        in->categoria == CAT_EXPRESS ? "EXPRESS" : "ESTANDAR",
        (long long)out->base_peso_c, (long long)out->costo_dist_c,
        (long long)out->recargo_c, (long long)out->descuento_c,
        (long long)out->total_c);
    if (rc < 0) {
        fclose(f);
        return ST_ERR_IO_WRITE;
    }
    if (fclose(f) != 0) return ST_ERR_IO_WRITE;
    return ST_OK;
}

status_t storage_leer_reporte(const char *path, char *buf, size_t cap)
{
    FILE *f;
    size_t n;

    if (path == NULL || buf == NULL || cap < 2) return ST_ERR_ARG;
    f = fopen(path, "r");
    if (f == NULL) return ST_ERR_IO_OPEN;
    n = fread(buf, 1, cap - 1, f);
    if (ferror(f)) {
        fclose(f);
        return ST_ERR_IO_READ;
    }
    buf[n] = '\0';
    fclose(f);
    return ST_OK;
}
