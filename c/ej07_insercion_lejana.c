/* Ejemplo 7. Heuristica voraz de insercion del mas lejano */
#include "algoritmos.h"
#include <stdio.h>
#include <stdlib.h>

long long insercion_lejana(const Instancia *p, int *ruta) {
    int n = p->n;
    int *sig   = reservar(n, sizeof *sig);     /* lista circular: sucesor        */
    int *cerca = reservar(n, sizeof *cerca);   /* distancia al ciclo parcial     */
    for (int j = 0; j < n; j++) cerca[j] = dist(p, 0, j);
    char *dentro = reservar(n, 1);
    dentro[0] = 1;                             /* ciclo inicial: 0 -> 0          */
    long long coste = 0;
    for (int paso = 1; paso < n; paso++) {
        int c = -1;                            /* seleccion: el mas alejado      */
        for (int j = 0; j < n; j++)
            if (!dentro[j] && (c < 0 || cerca[j] > cerca[c])) c = j;
        int pos = 0, aumento = INF;            /* insercion: el menor aumento    */
        for (int i = 0, k = 0; k < paso; k++, i = sig[i]) {
            int a = dist(p, i, c) + dist(p, c, sig[i]) - dist(p, i, sig[i]);
            if (a < aumento) { aumento = a; pos = i; }
        }
        sig[c] = sig[pos];
        sig[pos] = c;
        dentro[c] = 1;
        coste += aumento;
        for (int j = 0; j < n; j++)
            if (dist(p, c, j) < cerca[j]) cerca[j] = dist(p, c, j);
    }
    for (int i = 0, k = 0; k < n; k++, i = sig[i]) ruta[k] = i;
    free(sig); free(cerca); free(dentro);
    return coste;
}

#ifndef SIN_MAIN
int main(int argc, char **argv) {
    int n = arg_entero(argc, argv, 1, 12);
    Instancia *p = instancia_crear(n, arg_entero(argc, argv, 2, 7));
    int *ruta = reservar(n, sizeof *ruta);
    long long t = ahora_ns();
    long long c = insercion_lejana(p, ruta);
    t = ahora_ns() - t;
    printf("Coste acumulado: %lld  recalculado: %lld\n", c, coste_ruta(p, ruta));
    printf("Ruta: ");
    imprimir_ruta(n, ruta);
    printf("Tiempo: %.3f ms\n", t / 1e6);
    free(ruta);
    instancia_liberar(p);
    return 0;
}
#endif
