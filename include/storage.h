#ifndef STORAGE_H
#define STORAGE_H
#include <stddef.h>
#include "common.h"
#include "tarifas.h"

status_t storage_guardar_reporte(const char *path, const char *usuario,
                                 const tarifa_in_t *in, const tarifa_out_t *out);
status_t storage_leer_reporte(const char *path, char *buf, size_t cap);

#endif
