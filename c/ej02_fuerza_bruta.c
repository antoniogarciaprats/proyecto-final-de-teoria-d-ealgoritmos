/* Ejemplo 2. Fuerza bruta: evalua las (n-1)! rutas posibles */
#include "algoritmos.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static long long evaluadas;

static void cambiar(int *a, int *b) { int t = *a; *a = *b; *b = t; }

/* Siguiente permutacion en orden lexicografico; 0 si v ya era la ultima */
static int siguiente_permutacion(int *v, int m) {
    int i = m - 2;
    while (i >= 0 && v[i] >= v[i + 1]) i--;       /* 1. pivote               */
    if (i < 0) return 0;
    int j = m - 1;
    while (v[j] <= v[i]) j--;                     /* 2. sucesor del pivote   */
    cambiar(&v[i], &v[j]);                        /* 3. intercambio          */
    for (int a = i + 1, b = m - 1; a < b; a++, b--)
        cambiar(&v[a], &v[b]);                    /* 4. invertir el sufijo   */
    return 1;
}

long long fuerza_bruta(const Instancia *p, int *ruta) {
    int n = p->n;
    int *v = reservar(n, sizeof *v);
    for (int i = 0; i < n; i++) v[i] = i;         /* v[0] = 0 queda fijo     */
    long long mejor = INF;
    evaluadas = 0;
    do {
        long long c = coste_ruta(p, v);
        evaluadas++;
        if (c < mejor) {
            mejor = c;
            memcpy(ruta, v, n * sizeof *v);
        }
    } while (siguiente_permutacion(v + 1, n - 1));
    free(v);
    return mejor;
}

#ifndef SIN_MAIN
int main(int argc, char **argv) {
    int n = arg_entero(argc, argv, 1, 9);
    Instancia *p = instancia_crear(n, arg_entero(argc, argv, 2, 7));
    int *ruta = reservar(n, sizeof *ruta);
    long long t = ahora_ns();
    long long c = fuerza_bruta(p, ruta);
    t = ahora_ns() - t;
    printf("Rutas evaluadas: %lld\n", evaluadas);
    printf("Coste optimo: %lld\nRuta: ", c);
    imprimir_ruta(n, ruta);
    printf("Tiempo: %.3f ms\n", t / 1e6);
    free(ruta);
    instancia_liberar(p);
    return 0;
}
#endif
