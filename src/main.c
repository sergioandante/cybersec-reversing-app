#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "common.h"
#include "auth.h"
#include "tarifas.h"
#include "storage.h"
#include "logger.h"

#define LOG_PATH     "logs/bitacora.log"
#define REPORT_PATH  "data/reporte.txt"

static int leer_linea(const char *prompt, char *buf, size_t cap)
{
    printf("%s", prompt);
    fflush(stdout);
    if (fgets(buf, (int)cap, stdin) == NULL) return -1;
    buf[strcspn(buf, "\r\n")] = '\0';
    return 0;
}

static int leer_uint(const char *prompt, unsigned long *v)
{
    char b[32];
    char *end;
    if (leer_linea(prompt, b, sizeof b) != 0) return -1;
    *v = strtoul(b, &end, 10);
    return (end == b) ? -1 : 0;
}

static void imprimir_tarifa(const tarifa_out_t *o)
{
    printf("  Base por peso : %lld c\n  Costo distancia: %lld c\n  Recargo       : %lld c\n"
           "  Descuento     : %lld c\n  TOTAL         : %lld c\n",
           (long long)o->base_peso_c, (long long)o->costo_dist_c,
           (long long)o->recargo_c, (long long)o->descuento_c, (long long)o->total_c);
}

static int fase_login(auth_ctx_t *ctx)
{
    char u[64], p[64];
    status_t st;

    auth_init(ctx);
    for (;;) {
        if (leer_linea("Usuario: ", u, sizeof u) != 0) return 2;
        if (leer_linea("Clave: ", p, sizeof p) != 0) return 2;
        st = auth_login(ctx, u, p);
        if (st == ST_OK) {
            printf("[OK] Acceso concedido.\n");
            logger_log(LOG_INFO, "auth", st, "login correcto");
            return 0;
        }
        printf("[ERROR] %s (intento %d/%d)\n", status_str(st), ctx->intentos, AUTH_MAX_INTENTOS);
        logger_log(LOG_WARN, "auth", st, "login fallido");
        if (ctx->intentos >= AUTH_MAX_INTENTOS) {
            printf("[BLOQUEADO] %s\n", status_str(ST_ERR_AUTH_LOCK));
            logger_log(LOG_ERROR, "auth", ST_ERR_AUTH_LOCK, "cuenta bloqueada");
            return 2;
        }
    }
}

int main(void)
{
    auth_ctx_t ctx;
    tarifa_in_t in;
    tarifa_out_t out;
    int tiene_calculo = 0;
    int salida = 0;
    char op[16], buf[1024];
    unsigned long v;
    status_t st;

    if (logger_init(LOG_PATH) != ST_OK)
        fprintf(stderr, "[WARN] bitacora no disponible\n");
    logger_log(LOG_INFO, "main", ST_OK, "inicio");

    if (fase_login(&ctx) != 0) {
        logger_close();
        return 2;
    }

    for (;;) {
        printf("\n1) Calcular tarifa  2) Guardar reporte  3) Leer reporte  0) Salir\n");
        if (leer_linea("> ", op, sizeof op) != 0) break;

        if (strcmp(op, "0") == 0) break;

        if (strcmp(op, "1") == 0) {
            if (leer_uint("Peso (g): ", &v) != 0) { printf("[ERROR] entrada invalida\n"); continue; }
            in.peso_g = (uint32_t)v;
            if (leer_uint("Distancia (km): ", &v) != 0) { printf("[ERROR] entrada invalida\n"); continue; }
            in.distancia_km = (uint32_t)v;
            if (leer_uint("Categoria (0=estandar, 1=express): ", &v) != 0) { printf("[ERROR] entrada invalida\n"); continue; }
            in.categoria = (categoria_t)v;

            st = tarifas_calcular(&in, &out);
            if (st != ST_OK) {
                printf("[ERROR] %s\n", status_str(st));
                logger_log(LOG_WARN, "tarifas", st, "calculo rechazado");
                tiene_calculo = 0;
            } else {
                imprimir_tarifa(&out);
                logger_log(LOG_INFO, "tarifas", st, "calculo correcto");
                tiene_calculo = 1;
            }
        } else if (strcmp(op, "2") == 0) {
            if (!tiene_calculo) { printf("[ERROR] no hay calculo previo\n"); continue; }
            st = storage_guardar_reporte(REPORT_PATH, ctx.usuario, &in, &out);
            if (st != ST_OK) {
                printf("[ERROR] %s\n", status_str(st));
                logger_log(LOG_ERROR, "storage", st, "guardar reporte");
                salida = 3;
            } else {
                printf("[OK] Reporte guardado en %s\n", REPORT_PATH);
                logger_log(LOG_INFO, "storage", st, "reporte guardado");
            }
        } else if (strcmp(op, "3") == 0) {
            st = storage_leer_reporte(REPORT_PATH, buf, sizeof buf);
            if (st != ST_OK) {
                printf("[ERROR] %s\n", status_str(st));
                logger_log(LOG_ERROR, "storage", st, "leer reporte");
            } else {
                printf("%s", buf);
                logger_log(LOG_INFO, "storage", st, "reporte leido");
            }
        } else {
            printf("[ERROR] opcion no valida\n");
        }
    }

    logger_log(LOG_INFO, "main", ST_OK, "fin");
    logger_close();
    return salida;
}
