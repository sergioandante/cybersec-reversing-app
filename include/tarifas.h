#ifndef TARIFAS_H
#define TARIFAS_H
#include <stddef.h>
#include <stdint.h>
#include "common.h"

typedef enum { CAT_ESTANDAR = 0, CAT_EXPRESS = 1 } categoria_t;

typedef struct {
    uint32_t    peso_g;        /* 1..50000 */
    uint32_t    distancia_km;  /* 1..3000  */
    categoria_t categoria;
} tarifa_in_t;

typedef struct {
    int64_t base_peso_c;
    int64_t costo_dist_c;
    int64_t recargo_c;
    int64_t descuento_c;
    int64_t total_c;
} tarifa_out_t;

status_t tarifas_calcular(const tarifa_in_t *in, tarifa_out_t *out);

#endif
