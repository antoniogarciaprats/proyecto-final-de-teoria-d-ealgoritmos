/* Ejemplo 14. Localidad de memoria: recorrer una matriz por filas o por columnas */
#include "comun.h"
#include <stdio.h>
#include <stdlib.h>

static long long por_filas(const int *M, int n) {
    long long s = 0;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) s += M[(size_t)i * n + j];
    return s;
}

static long long por_columnas(const int *M, int n) {
    long long s = 0;
    for (int j = 0; j < n; j++)
        for (int i = 0; i < n; i++) s += M[(size_t)i * n + j];
    return s;
}

int main(int argc, char **argv) {
    int maximo = arg_entero(argc, argv, 1, 4096);
    printf("    n   ns/elem filas   ns/elem columnas   cociente\n");
    for (int n = 256; n <= maximo; n *= 2) {
        size_t total = (size_t)n * n;
        int *M = reservar(total, sizeof *M);
        for (size_t k = 0; k < total; k++) M[k] = (int)(k % 1000);
        double filas = 1e18, columnas = 1e18;
        long long s1 = 0, s2 = 0;
        for (int r = 0; r < 5; r++) {                      /* mejor de cinco     */
            long long t0 = ahora_ns();
            s1 = por_filas(M, n);
            long long t1 = ahora_ns();
            s2 = por_columnas(M, n);
            long long t2 = ahora_ns();
            if (t1 - t0 < filas) filas = t1 - t0;
            if (t2 - t1 < columnas) columnas = t2 - t1;
        }
        printf("%5d   %13.3f   %16.3f   %8.1f%s\n", n, filas / total, columnas / total,
               columnas / filas, s1 == s2 ? "" : "  ERROR");
        free(M);
    }
    return 0;
}
