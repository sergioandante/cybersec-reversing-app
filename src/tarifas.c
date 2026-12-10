#include "tarifas.h"

#define PESO_MAX_G        50000u
#define DIST_MAX_KM       3000u
#define TRAMO1_MAX_G      1000u
#define TRAMO2_MAX_G      5000u
#define BASE_TRAMO1_C     500
#define BASE_TRAMO2_C     1200
#define BASE_TRAMO3_C     3000
#define CENTAVOS_POR_KM   10
#define RECARGO_EXPRESS_C 250   /* permil: 25% */
#define UMBRAL_DESC_C     20000 /* S/200.00 */
#define DESCUENTO_PERMIL  100   /* 10% */

status_t tarifas_calcular(const tarifa_in_t *in, tarifa_out_t *out)
{
    int64_t neto;

    if (in == NULL || out == NULL) return ST_ERR_ARG;
    if (in->peso_g == 0 || in->peso_g > PESO_MAX_G) return ST_ERR_PESO;
    if (in->distancia_km == 0 || in->distancia_km > DIST_MAX_KM) return ST_ERR_DIST;
    if (in->categoria != CAT_ESTANDAR && in->categoria != CAT_EXPRESS) return ST_ERR_CATEGORIA;

    /* Tramos escalonados por peso */
    if (in->peso_g <= TRAMO1_MAX_G)
        out->base_peso_c = BASE_TRAMO1_C;
    else if (in->peso_g <= TRAMO2_MAX_G)
        out->base_peso_c = BASE_TRAMO2_C;
    else
        out->base_peso_c = BASE_TRAMO3_C;

    out->costo_dist_c = (int64_t)in->distancia_km * CENTAVOS_POR_KM;

    /* Recargo unico: categoria express */
    neto = out->base_peso_c + out->costo_dist_c;
    if (in->categoria == CAT_EXPRESS)
        out->recargo_c = neto * RECARGO_EXPRESS_C / 1000;
    else
        out->recargo_c = 0;
    neto += out->recargo_c;

    /* Descuento unico al superar el umbral */
    if (neto >= UMBRAL_DESC_C)
        out->descuento_c = neto * DESCUENTO_PERMIL / 1000;
    else
        out->descuento_c = 0;

    out->total_c = neto - out->descuento_c;
    return ST_OK;
}
