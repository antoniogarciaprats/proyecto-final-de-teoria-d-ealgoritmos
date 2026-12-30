/* Ejemplo 6. Heuristica voraz del vecino mas proximo con arranque multiple */
#include "algoritmos.h"
#include <stdio.h>
#include <stdlib.h>

long long vecino_proximo(const Instancia *p, int *ruta) {
    return vecino_desde(p, 0, ruta);
}

#ifndef SIN_MAIN
/* Gira el ciclo para que comience en el deposito (no altera su coste) */
static void girar(int n, const int *origen, int *destino) {
    int k = 0;
    while (origen[k] != 0) k++;
    for (int i = 0; i < n; i++) destino[i] = origen[(k + i) % n];
}

int main(int argc, char **argv) {
    int n = arg_entero(argc, argv, 1, 12);
    Instancia *p = instancia_crear(n, arg_entero(argc, argv, 2, 7));
    int *ruta = reservar(n, sizeof *ruta), *mejor = reservar(n, sizeof *mejor);
    long long t = ahora_ns(), minimo = INF, maximo = 0, suma = 0;
    int origen = 0;
    printf("Desde el deposito: %lld\n", vecino_proximo(p, ruta));
    for (int s = 0; s < n; s++) {
        long long c = vecino_desde(p, s, ruta);
        suma += c;
        if (c > maximo) maximo = c;
        if (c < minimo) { minimo = c; origen = s; girar(n, ruta, mejor); }
    }
    printf("Arranque multiple: mejor %lld (origen %d), peor %lld, media %.1f\n",
           minimo, origen, maximo, (double)suma / n);
    printf("Ruta: ");
    imprimir_ruta(n, mejor);
    printf("Tiempo: %.3f ms\n", (ahora_ns() - t) / 1e6);
    free(ruta); free(mejor);
    instancia_liberar(p);
    return 0;
}
#endif
