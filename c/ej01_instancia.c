/* Ejemplo 1. Instancias reproducibles y validacion de rutas */
#include "comun.h"
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char **argv) {
    int n = arg_entero(argc, argv, 1, 6);
    int semilla = arg_entero(argc, argv, 2, 7);

    uint32_t s = 1;                       /* prueba de conformidad del generador */
    for (int i = 0; i < 10000; i++) azar(&s);
    printf("Valor 10000 de MINSTD: %u\n", s);

    Instancia *p = instancia_crear(n, semilla);
    printf("Instancia n=%d semilla=%d\n", n, semilla);
    for (int i = 0; i < n; i++)
        printf("  punto %2d: (%4d, %4d)\n", i, p->x[i], p->y[i]);

    printf("Matriz de distancias:\n");
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) printf("%6d", dist(p, i, j));
        printf("\n");
    }

    int *ruta = reservar(n, sizeof *ruta);
    for (int i = 0; i < n; i++) ruta[i] = i;
    printf("Ruta: ");
    imprimir_ruta(n, ruta);
    printf("Coste: %lld  valida: %s\n", coste_ruta(p, ruta),
           ruta_valida(n, ruta) ? "si" : "no");
    ruta[n - 1] = 0;                      /* error deliberado: repite el deposito */
    printf("Ruta alterada valida: %s\n", ruta_valida(n, ruta) ? "si" : "no");

    free(ruta);
    instancia_liberar(p);
    return 0;
}
