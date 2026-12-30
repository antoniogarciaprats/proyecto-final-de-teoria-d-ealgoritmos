/* Ejemplo 12. Reparto con flota de capacidad limitada: solucion exacta */
#include "comun.h"
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char **argv) {
    int n = arg_entero(argc, argv, 1, 11), semilla = arg_entero(argc, argv, 2, 5);
    int Q = arg_entero(argc, argv, 3, 20), m = n - 1;
    Instancia *p = instancia_crear(n, semilla);
    int *dem = demandas_crear(n, semilla, 1, 9);
    size_t total = (size_t)1 << m;
    long long t = ahora_ns();

    /* Fase 1: Held-Karp para TODOS los subconjuntos; ciclo[S] = mejor vuelta */
    int *T = reservar(total * m, sizeof *T);
    int *ciclo = reservar(total, sizeof *ciclo), *carga = reservar(total, sizeof *carga);
    for (size_t S = 1; S < total; S++) {
        ciclo[S] = INF;
        for (int j = 0; j < m; j++) {
            if (!(S >> j & 1)) continue;
            size_t R = S ^ ((size_t)1 << j);
            carga[S] = carga[R] + dem[j + 1];
            int c = R ? INF : dist(p, 0, j + 1);
            for (int k = 0; k < m; k++)
                if ((R >> k & 1) && T[R * m + k] + dist(p, k + 1, j + 1) < c)
                    c = T[R * m + k] + dist(p, k + 1, j + 1);
            T[S * m + j] = c;
            if (c + dist(p, j + 1, 0) < ciclo[S]) ciclo[S] = c + dist(p, j + 1, 0);
        }
    }

    /* Fase 2: F[S] = coste minimo de atender S con camiones de capacidad Q */
    int *F = reservar(total, sizeof *F), *corte = reservar(total, sizeof *corte);
    long long probados = 0;
    for (size_t S = 1; S < total; S++) {
        size_t bajo = S & -S;                     /* cliente de menor indice      */
        F[S] = INF;
        for (size_t A = S; A; A = (A - 1) & S) {  /* submascaras no vacias de S   */
            if (!(A & bajo)) continue;            /* evita repetir particiones    */
            probados++;
            if (carga[A] > Q || F[S ^ A] == INF) continue;
            if (ciclo[A] + F[S ^ A] < F[S]) {
                F[S] = ciclo[A] + F[S ^ A];
                corte[S] = (int)A;
            }
        }
    }

    printf("Clientes: %d  capacidad: %d  demanda total: %d\n", m, Q, carga[total - 1]);
    printf("Subconjuntos probados: %lld\n", probados);
    printf("Coste optimo de la flota: %d\n", F[total - 1]);
    int camion = 1;
    for (size_t S = total - 1; S && F[S] < INF; S ^= corte[S]) {
        size_t A = corte[S];
        printf("Camion %d: carga %2d, distancia %4d, clientes", camion++, carga[A], ciclo[A]);
        for (int j = 0; j < m; j++) if (A >> j & 1) printf(" %d", j + 1);
        printf("\n");
    }
    printf("Tiempo: %.3f ms\n", (ahora_ns() - t) / 1e6);
    free(T); free(ciclo); free(carga); free(F); free(corte); free(dem);
    instancia_liberar(p);
    return 0;
}
