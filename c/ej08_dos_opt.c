/* Ejemplo 8. Mejora local 2-opt sobre la ruta del vecino mas proximo */
#include "algoritmos.h"
#include <stdio.h>
#include <stdlib.h>

static int pasadas, movimientos;

long long dos_opt(const Instancia *p, int *ruta) {
    int n = p->n, mejora = 1;
    long long coste = vecino_desde(p, 0, ruta);
    pasadas = movimientos = 0;
    while (mejora) {
        mejora = 0;
        pasadas++;
        for (int i = 0; i < n - 2; i++)
            for (int j = i + 2; j < n; j++) {
                if (i == 0 && j == n - 1) continue;       /* aristas contiguas  */
                int a = ruta[i], b = ruta[i + 1];
                int c = ruta[j], d = ruta[(j + 1) % n];
                int delta = dist(p, a, c) + dist(p, b, d)
                          - dist(p, a, b) - dist(p, c, d);
                if (delta >= 0) continue;
                for (int x = i + 1, y = j; x < y; x++, y--) {   /* invertir     */
                    int t = ruta[x]; ruta[x] = ruta[y]; ruta[y] = t;
                }
                coste += delta;
                movimientos++;
                mejora = 1;
            }
    }
    return coste;
}

#ifndef SIN_MAIN
int main(int argc, char **argv) {
    int n = arg_entero(argc, argv, 1, 60);
    Instancia *p = instancia_crear(n, arg_entero(argc, argv, 2, 7));
    int *ruta = reservar(n, sizeof *ruta);
    long long inicial = vecino_desde(p, 0, ruta);
    long long t = ahora_ns();
    long long c = dos_opt(p, ruta);
    t = ahora_ns() - t;
    printf("Vecino mas proximo: %lld\n", inicial);
    printf("Tras 2-opt: %lld  (%.2f %% menos)\n", c, 100.0 * (inicial - c) / inicial);
    printf("Pasadas: %d  movimientos: %d\n", pasadas, movimientos);
    printf("Comprobacion: %s\n",
           ruta_valida(n, ruta) && coste_ruta(p, ruta) == c ? "correcta" : "ERROR");
    printf("Tiempo: %.3f ms\n", t / 1e6);
    free(ruta);
    instancia_liberar(p);
    return 0;
}
#endif
