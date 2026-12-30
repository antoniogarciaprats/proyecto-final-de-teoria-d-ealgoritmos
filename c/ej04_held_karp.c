/* Ejemplo 4. Programacion dinamica de Bellman-Held-Karp */
#include "algoritmos.h"
#include <stdio.h>
#include <stdlib.h>

/* T[S*m + j]: camino minimo 0 -> ... -> j+1 que visita justo los clientes de S.
   El cliente c (1..n-1) ocupa el bit c-1 de la mascara S; m = n-1.            */
long long held_karp(const Instancia *p, int *ruta) {
    int m = p->n - 1;
    size_t total = (size_t)1 << m;
    int *T = reservar(total * m, sizeof *T);

    for (size_t S = 1; S < total; S++) {
        for (int j = 0; j < m; j++) {
            if (!(S >> j & 1)) continue;
            size_t R = S ^ ((size_t)1 << j);          /* S sin j              */
            int mejor = INF;
            if (R == 0) {
                mejor = dist(p, 0, j + 1);            /* caso base            */
            } else {
                const int *fila = T + R * m;
                for (int k = 0; k < m; k++)
                    if (R >> k & 1) {
                        int c = fila[k] + dist(p, k + 1, j + 1);
                        if (c < mejor) mejor = c;
                    }
            }
            T[S * m + j] = mejor;
        }
    }

    /* Cierre del ciclo y reconstruccion hacia atras, sin tabla de padres */
    size_t S = total - 1;
    int ultimo = 0, mejor = INF;
    for (int j = 0; j < m; j++) {
        int c = T[S * m + j] + dist(p, j + 1, 0);
        if (c < mejor) { mejor = c; ultimo = j; }
    }
    ruta[0] = 0;
    for (int pos = m; pos >= 1; pos--) {
        ruta[pos] = ultimo + 1;
        size_t R = S ^ ((size_t)1 << ultimo);
        int objetivo = T[S * m + ultimo];
        for (int k = 0; R && k < m; k++)
            if ((R >> k & 1) && T[R * m + k] + dist(p, k + 1, ultimo + 1) == objetivo) {
                ultimo = k;
                break;
            }
        S = R;
    }
    free(T);
    return mejor;
}

#ifndef SIN_MAIN
int main(int argc, char **argv) {
    int n = arg_entero(argc, argv, 1, 14);
    Instancia *p = instancia_crear(n, arg_entero(argc, argv, 2, 7));
    int *ruta = reservar(n, sizeof *ruta);
    long long t = ahora_ns();
    long long c = held_karp(p, ruta);
    t = ahora_ns() - t;
    printf("Tabla: %lld celdas, %lld bytes\n", (long long)(n - 1) << (n - 1),
           ((long long)(n - 1) << (n - 1)) * 4);
    printf("Coste optimo: %lld\nRuta: ", c);
    imprimir_ruta(n, ruta);
    printf("Tiempo: %.3f ms\n", t / 1e6);
    free(ruta);
    instancia_liberar(p);
    return 0;
}
#endif
