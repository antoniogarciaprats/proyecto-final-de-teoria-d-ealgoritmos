/* Ejemplo 13. Reparto con capacidad: algoritmo de los ahorros (voraz) */
#include "comun.h"
#include <stdio.h>
#include <stdlib.h>

typedef struct { int ahorro, i, j; } Par;

static int comparar(const void *u, const void *v) {
    const Par *a = u, *b = v;
    if (a->ahorro != b->ahorro) return a->ahorro > b->ahorro ? -1 : 1;
    if (a->i != b->i) return a->i < b->i ? -1 : 1;
    return a->j < b->j ? -1 : a->j > b->j;
}

int main(int argc, char **argv) {
    int n = arg_entero(argc, argv, 1, 11), semilla = arg_entero(argc, argv, 2, 5);
    int Q = arg_entero(argc, argv, 3, 20);
    Instancia *p = instancia_crear(n, semilla);
    int *dem = demandas_crear(n, semilla, 1, 9);
    long long t = ahora_ns();

    Par *pares = reservar((size_t)n * n / 2 + 1, sizeof *pares);
    int m = 0;
    for (int i = 1; i < n; i++)
        for (int j = i + 1; j < n; j++) {
            int s = dist(p, 0, i) + dist(p, 0, j) - dist(p, i, j);
            pares[m++] = (Par){ s, i, j };
        }
    qsort(pares, m, sizeof *pares, comparar);

    /* Cada cliente empieza solo. rutas[r] guarda la secuencia de la ruta r */
    int *ruta_de = reservar(n, sizeof(int)), *carga = reservar(n, sizeof(int));
    int *largo = reservar(n, sizeof(int)), *rutas = reservar((size_t)n * n, sizeof(int));
    for (int i = 1; i < n; i++) {
        ruta_de[i] = i;
        carga[i] = dem[i];
        largo[i] = 1;
        rutas[i * n] = i;
    }
    int fusiones = 0;
    for (int k = 0; k < m && pares[k].ahorro > 0; k++) {
        int i = pares[k].i, j = pares[k].j, a = ruta_de[i], b = ruta_de[j];
        if (a == b || carga[a] + carga[b] > Q) continue;
        int *A = rutas + a * n, *B = rutas + b * n, la = largo[a], lb = largo[b];
        int i_ini = A[0] == i, i_fin = A[la - 1] == i;
        int j_ini = B[0] == j, j_fin = B[lb - 1] == j;
        if (!(i_ini || i_fin) || !(j_ini || j_fin)) continue;   /* punto interior */
        if (!i_fin)                              /* i debe quedar al final de A   */
            for (int x = 0, y = la - 1; x < y; x++, y--) {
                int z = A[x]; A[x] = A[y]; A[y] = z;
            }
        for (int x = 0; x < lb; x++) {           /* y j al principio de B         */
            A[la + x] = j_ini ? B[x] : B[lb - 1 - x];
            ruta_de[B[x]] = a;
        }
        largo[a] += lb;
        largo[b] = 0;
        carga[a] += carga[b];
        fusiones++;
    }

    int total = 0, camion = 1;
    for (int r = 1; r < n; r++) {
        if (largo[r] == 0) continue;
        int *A = rutas + r * n, d = dist(p, 0, A[0]) + dist(p, A[largo[r] - 1], 0);
        for (int x = 0; x + 1 < largo[r]; x++) d += dist(p, A[x], A[x + 1]);
        total += d;
        printf("Camion %d: carga %2d, distancia %4d, ruta 0", camion++, carga[r], d);
        for (int x = 0; x < largo[r]; x++) printf("-%d", A[x]);
        printf("-0\n");
    }
    printf("Fusiones: %d  coste total: %d\n", fusiones, total);
    printf("Tiempo: %.3f ms\n", (ahora_ns() - t) / 1e6);
    free(pares); free(ruta_de); free(carga); free(largo); free(rutas); free(dem);
    instancia_liberar(p);
    return 0;
}
