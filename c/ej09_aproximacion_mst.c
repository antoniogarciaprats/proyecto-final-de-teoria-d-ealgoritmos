/* Ejemplo 9. 2-aproximacion basada en el arbol de recubrimiento minimo */
#include "algoritmos.h"
#include <stdio.h>
#include <stdlib.h>

static long long peso_mst;

long long aproximacion_mst(const Instancia *p, int *ruta) {
    int n = p->n;
    int *padre = reservar(n, sizeof *padre), *cerca = reservar(n, sizeof *cerca);
    char *dentro = reservar(n, 1);
    for (int j = 1; j < n; j++) cerca[j] = dist(p, 0, j);
    dentro[0] = 1;
    peso_mst = 0;
    for (int k = 1; k < n; k++) {                      /* Prim en O(n^2)        */
        int u = -1;
        for (int j = 0; j < n; j++)
            if (!dentro[j] && (u < 0 || cerca[j] < cerca[u])) u = j;
        dentro[u] = 1;
        peso_mst += cerca[u];
        for (int j = 0; j < n; j++)
            if (!dentro[j] && dist(p, u, j) < cerca[j]) {
                cerca[j] = dist(p, u, j);
                padre[j] = u;
            }
    }
    /* Recorrido en preorden con pila; los hijos se apilan de mayor a menor */
    int *pila = reservar(n, sizeof *pila), cima = 0, pos = 0;
    pila[cima++] = 0;
    while (cima > 0) {
        int u = pila[--cima];
        ruta[pos++] = u;
        for (int j = n - 1; j >= 1; j--)
            if (padre[j] == u) pila[cima++] = j;
    }
    free(padre); free(cerca); free(dentro); free(pila);
    return coste_ruta(p, ruta);
}

#ifndef SIN_MAIN
int main(int argc, char **argv) {
    int n = arg_entero(argc, argv, 1, 12);
    Instancia *p = instancia_crear(n, arg_entero(argc, argv, 2, 7));
    int *ruta = reservar(n, sizeof *ruta);
    long long t = ahora_ns();
    long long c = aproximacion_mst(p, ruta);
    t = ahora_ns() - t;
    printf("Peso del arbol: %lld  (cota inferior del optimo)\n", peso_mst);
    printf("Coste de la ruta: %lld  (%.3f veces el arbol)\n", c, (double)c / peso_mst);
    printf("Ruta: ");
    imprimir_ruta(n, ruta);
    printf("Tiempo: %.3f ms\n", t / 1e6);
    free(ruta);
    instancia_liberar(p);
    return 0;
}
#endif
