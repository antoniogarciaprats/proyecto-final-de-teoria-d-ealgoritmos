/* Ejemplo 3. Vuelta atras con tres niveles de poda */
#include "algoritmos.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    const Instancia *p;
    int  poda;                /* 0: ninguna, 1: coste parcial, 2: cota inferior */
    int *orden;               /* orden[i*(n-1)+k]: k-esimo vecino mas cercano   */
    int *minimo;              /* arista mas barata que toca cada punto          */
    int *parcial, *mejor_ruta;
    char *visto;
    long long mejor, nodos;
} Busqueda;

static void explorar(Busqueda *b, int nivel, long long coste, long long resto) {
    int n = b->p->n, actual = b->parcial[nivel - 1];
    b->nodos++;
    if (nivel == n) {                                  /* ruta completa: cerrar */
        long long total = coste + dist(b->p, actual, 0);
        if (total < b->mejor) {
            b->mejor = total;
            memcpy(b->mejor_ruta, b->parcial, n * sizeof(int));
        }
        return;
    }
    if (b->poda == 1 && coste >= b->mejor) return;
    if (b->poda == 2 && coste + resto >= b->mejor) return;
    for (int k = 0; k < n - 1; k++) {
        int j = b->orden[actual * (n - 1) + k];
        if (b->visto[j]) continue;
        b->visto[j] = 1;                               /* decidir               */
        b->parcial[nivel] = j;
        explorar(b, nivel + 1, coste + dist(b->p, actual, j),
                 resto - b->minimo[actual]);
        b->visto[j] = 0;                               /* deshacer              */
    }
}

static long long resolver(const Instancia *p, int *ruta, int poda, long long *nodos) {
    int n = p->n;
    Busqueda b = { .p = p, .poda = poda, .mejor_ruta = ruta, .mejor = INF };
    b.orden   = reservar((size_t)n * (n - 1), sizeof(int));
    b.minimo  = reservar(n, sizeof(int));
    b.parcial = reservar(n, sizeof(int));
    b.visto   = reservar(n, 1);
    long long resto = 0;
    for (int i = 0; i < n; i++) {
        int *fila = b.orden + i * (n - 1), m = 0;
        for (int j = 0; j < n; j++) {                  /* insercion ordenada    */
            if (j == i) continue;
            int k = m++;
            while (k > 0 && dist(p, i, fila[k - 1]) > dist(p, i, j)) {
                fila[k] = fila[k - 1];
                k--;
            }
            fila[k] = j;
        }
        b.minimo[i] = dist(p, i, fila[0]);
        resto += b.minimo[i];
    }
    b.visto[0] = 1;                                    /* parcial[0] = 0        */
    explorar(&b, 1, 0, resto);
    if (nodos) *nodos = b.nodos;
    free(b.orden); free(b.minimo); free(b.parcial); free(b.visto);
    return b.mejor;
}

long long backtracking(const Instancia *p, int *ruta) {
    return resolver(p, ruta, 2, NULL);
}

#ifndef SIN_MAIN
int main(int argc, char **argv) {
    static const char *nombre[] = { "sin poda", "coste parcial", "cota inferior" };
    int n = arg_entero(argc, argv, 1, 10);
    Instancia *p = instancia_crear(n, arg_entero(argc, argv, 2, 7));
    int *ruta = reservar(n, sizeof *ruta);
    long long t = ahora_ns(), nodos;
    for (int poda = 0; poda < 3; poda++) {
        long long c = resolver(p, ruta, poda, &nodos);
        printf("%-14s coste %lld  nodos %lld\n", nombre[poda], c, nodos);
    }
    printf("Ruta: ");
    imprimir_ruta(n, ruta);
    printf("Tiempo: %.3f ms\n", (ahora_ns() - t) / 1e6);
    free(ruta);
    instancia_liberar(p);
    return 0;
}
#endif
