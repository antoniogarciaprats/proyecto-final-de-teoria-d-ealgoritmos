/* Ejemplo 11. Asignacion de conductores a rutas con incompatibilidades */
#include "comun.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int n, *coste;                           /* coste[i*n + j]; INF = vetado */
static int mejor, *asignada, *actual, *minimo;
static char *ocupada;
static long long nodos;

/* Tecnica 1: vuelta atras. 'resto' = suma de minimos de las filas pendientes */
static void explorar(int i, int acumulado, int resto) {
    nodos++;
    if (acumulado + resto >= mejor) return;
    if (i == n) {
        mejor = acumulado;
        memcpy(asignada, actual, n * sizeof(int));
        return;
    }
    for (int j = 0; j < n; j++) {
        int c = coste[i * n + j];
        if (ocupada[j] || c == INF) continue;
        ocupada[j] = 1;
        actual[i] = j;
        explorar(i + 1, acumulado + c, resto - minimo[i]);
        ocupada[j] = 0;
    }
}

/* Tecnica 2: programacion dinamica. T[S] = coste minimo de cubrir las rutas S
   con los |S| primeros conductores                                            */
static int dinamica(void) {
    size_t total = (size_t)1 << n;
    int *T = reservar(total, sizeof *T);
    for (size_t S = 1; S < total; S++) {
        int i = -1;                             /* i = |S| - 1                  */
        for (size_t x = S; x; x &= x - 1) i++;
        T[S] = INF;
        for (int j = 0; j < n; j++) {
            if (!(S >> j & 1) || coste[i * n + j] == INF) continue;
            int previo = T[S ^ ((size_t)1 << j)];
            if (previo < INF && previo + coste[i * n + j] < T[S])
                T[S] = previo + coste[i * n + j];
        }
    }
    int r = T[total - 1];
    free(T);
    return r;
}

/* Tecnica 3: voraz. Cada conductor toma la ruta libre y compatible mas barata */
static int voraz(void) {
    int total = 0;
    memset(ocupada, 0, n);
    for (int i = 0; i < n; i++) {
        int k = -1;
        for (int j = 0; j < n; j++)
            if (!ocupada[j] && coste[i * n + j] < INF &&
                (k < 0 || coste[i * n + j] < coste[i * n + k])) k = j;
        if (k < 0) return INF;                  /* callejon sin salida          */
        ocupada[k] = 1;
        total += coste[i * n + k];
    }
    return total;
}

int main(int argc, char **argv) {
    n = arg_entero(argc, argv, 1, 12);
    uint32_t s = arg_entero(argc, argv, 2, 7);
    coste = reservar((size_t)n * n, sizeof(int));
    asignada = reservar(n, sizeof(int));
    actual = reservar(n, sizeof(int));
    minimo = reservar(n, sizeof(int));
    ocupada = reservar(n, 1);
    int resto = 0;
    for (int i = 0; i < n; i++) {
        minimo[i] = INF;
        for (int j = 0; j < n; j++) {
            int c = azar_entre(&s, 10, 99), veto = azar(&s) % 5 == 0;
            coste[i * n + j] = veto && i != j ? INF : c;     /* diagonal factible */
            if (coste[i * n + j] < minimo[i]) minimo[i] = coste[i * n + j];
        }
        resto += minimo[i];
    }
    long long t = ahora_ns();
    mejor = INF;
    explorar(0, 0, resto);
    printf("Vuelta atras:          %d  (nodos %lld)\n", mejor, nodos);
    printf("Programacion dinamica: %d  (estados %lld)\n", dinamica(), 1LL << n);
    int v = voraz();
    if (v == INF) printf("Voraz:                 sin solucion\n");
    else printf("Voraz:                 %d  (%.1f %% peor)\n", v, 100.0 * (v - mejor) / mejor);
    printf("Asignacion optima:");
    for (int i = 0; i < n; i++) printf(" %d->%d", i, asignada[i]);
    printf("\nTiempo: %.3f ms\n", (ahora_ns() - t) / 1e6);
    free(coste); free(asignada); free(actual); free(minimo); free(ocupada);
    return 0;
}
