# INTERNAL_MAP: mapa lógico (sin direcciones ni offsets)

Documento del equipo que desarrolla. NO se copia junto a los binarios de `bin/`. Para el análisis estático a ciegas, trabaja solo con `bin/app_release` y consulta este mapa al final para validar hallazgos.

## 1. Módulos y funciones

| Módulo | Archivo | Función | Rol |
|---|---|---|---|
| main | src/main.c | `main` | Flujo: login → menú (1 calcular, 2 guardar, 3 leer, 0 salir) |
| main | src/main.c | `fase_login` | Hasta 3 intentos; sale con código 2 si se bloquea |
| main | src/main.c | `leer_linea`, `leer_uint`, `imprimir_tarifa` | Entrada/salida de consola |
| auth | src/auth.c | `auth_init`, `auth_login` | Validación con `strcmp` contra constantes en `.rodata` |
| tarifas | src/tarifas.c | `tarifas_calcular` | Validación + tramos + recargo + descuento |
| storage | src/storage.c | `storage_guardar_reporte`, `storage_leer_reporte` | E/S con `fopen/fprintf/fread` y control de errores |
| logger | src/logger.c | `logger_init`, `logger_log`, `logger_close`, `status_str` | Bitácora en `logs/bitacora.log` y texto por código |

## 2. Códigos de estado (`status_t`, valor de retorno en `eax`)

| Código | Nombre | Significado |
|---|---|---|
| 0 | ST_OK | Éxito |
| 1 | ST_ERR_ARG | Puntero nulo o parámetro inválido |
| 10 / 11 / 12 | ST_ERR_AUTH_USER / PASS / LOCK | Usuario mal, clave mal, bloqueo por 3 intentos |
| 20 / 21 / 22 | ST_ERR_PESO / DIST / CATEGORIA | Rango inválido |
| 30 / 31 / 32 | ST_ERR_IO_OPEN / READ / WRITE | Fallo de archivo |

Códigos de salida del proceso: 0 normal, 2 login bloqueado, 3 error de escritura de reporte.

## 3. Autenticación (auth)

- Usuario y clave fijos y en texto plano en `.rodata`.
- Orden de comprobación: usuario primero (retorna 10 si falla), después clave (11). El contador `intentos` sube en cada fallo; con 3 fallos devuelve 12.
- Ramas CFG: argumentos nulos → usuario ≠ → clave ≠ → éxito.

## 4. Módulo 2B: motor de tarifas

Entradas: `peso_g` (1..50000), `distancia_km` (1..3000), `categoria` (0 estándar, 1 express). Dinero en centavos.

1. **Validación** (retorno temprano): peso → 20, distancia → 21, categoría → 22.
2. **Tramos por peso** (`if / else if / else`): hasta 1000 g → 500; hasta 5000 g → 1200; mayor → 3000.
3. **Distancia**: `km * 10`.
4. **Recargo único**: si categoría es express, `neto * 250 / 1000` (25%); si no, 0.
5. **Descuento único**: si `neto >= 20000`, `neto * 100 / 1000` (10%); si no, 0.
6. **Total** = neto − descuento.

Ramas del CFG (en orden): 3 validaciones de error, 3 tramos de peso, recargo sí/no, descuento sí/no, retorno OK.

## 5. Casos de prueba (centavos)

| # | peso_g | km | cat | Qué ejercita | Total esperado |
|---|---|---|---|---|---|
| 1 | 0 | 50 | 0 | Error de rango de peso | `ST_ERR_PESO` (20) |
| 2 | 1000 | 50 | 0 | Frontera tramo 1 | 1000 |
| 3 | 1001 | 50 | 0 | Primer valor del tramo 2 | 1700 |
| 4 | 5000 | 100 | 0 | Frontera tramo 2 | 2200 |
| 5 | 5001 | 100 | 0 | Primer valor del tramo 3 | 4000 |
| 6 | 1000 | 50 | 1 | Recargo express (+250) | 1250 |
| 7 | 5001 | 1699 | 0 | Neto 19990, justo bajo el umbral: sin descuento | 19990 |
| 8 | 5001 | 1700 | 0 | Neto 20000, en el umbral: descuento 10% | 18000 |

Prueba rápida por entrada estándar (desde la raíz del proyecto, tras `make`):
`printf "admin\nCyber2026!\n1\n5001\n1700\n0\n0\n" | ./bin/app_release`

## 6. Archivos y cadenas del programa

- Entrada/salida: `data/reporte.txt` (clave=valor, una por línea) y `logs/bitacora.log`.
- Formato de bitácora: `[fecha hora] [NIVEL] [modulo] code=N mensaje`.
- Cadenas observables con `strings`: prompts del menú, mensajes `[OK]/[ERROR]/[BLOQUEADO]`, textos de `status_str`, rutas de archivos, formato del reporte y las credenciales.

## 7. Diferencias esperadas debug vs release

- `app_debug` (`-g -O0`): con `.symtab` y `.debug_info`, nombres de funciones y variables locales en Ghidra/GDB.
- `app_release` (`-O1 -s`): sin `.symtab`; funciones como `FUN_xxxx`. `-O1` puede sustituir las divisiones por 1000 con multiplicación por constante mágica y convertir saltos simples en `cmov`/`set`.
- Ambos: ELF x86_64 PIE dinámico; las funciones de libc (`strcmp`, `fopen`, `fprintf`…) quedan visibles como importaciones y sirven de anclas.

## 8. Guía de análisis sugerida en Kali

1. `file`, `readelf -h -S`, `readelf --dyn-syms`.
2. `strings -n 6` y buscar prompts, credenciales y rutas.
3. `objdump -d -M intel` en `main` y en la función con `strcmp`.
4. Ghidra: reconstruir `fase_login`, `tarifas_calcular` y el CFG; recuperar umbrales (1000, 5000, 20000), tarifas (500, 1200, 3000, 10) y porcentajes (250, 100 permil).
5. Opcional: GDB con puntos de interrupción en `strcmp` y `fopen`.
