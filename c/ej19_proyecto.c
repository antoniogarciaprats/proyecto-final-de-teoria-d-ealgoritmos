/* Ejemplo 19. Proyecto integrador: un ejecutable, ocho algoritmos, salida CSV
   Uso: ej19_proyecto <algoritmo> <n> <semilla> <repeticiones> <calentamiento_ms> */
#include "algoritmos.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef long long (*Algoritmo)(const Instancia *, int *);

static const struct { const char *clave; Algoritmo f; } TABLA[] = {
    { "fb",   fuerza_bruta     }, { "bt",  backtracking     },
    { "pd",   held_karp        }, { "rp",  ramificacion_poda },
    { "vp",   vecino_proximo   }, { "il",  insercion_lejana },
    { "2opt", dos_opt          }, { "mst", aproximacion_mst },
};
#define CUANTOS (sizeof TABLA / sizeof TABLA[0])

static int comparar(const void *a, const void *b) {
    long long x = *(const long long *)a, y = *(const long long *)b;
    return (x > y) - (x < y);
}

int main(int argc, char **argv) {
    const char *clave = argc > 1 ? argv[1] : "pd";
    int n = arg_entero(argc, argv, 2, 12), semilla = arg_entero(argc, argv, 3, 7);
    int reps = arg_entero(argc, argv, 4, 5);
    long long calentar = arg_entero(argc, argv, 5, 200) * 1000000LL;
    Algoritmo f = NULL;
    for (size_t k = 0; k < CUANTOS; k++)
        if (strcmp(TABLA[k].clave, clave) == 0) f = TABLA[k].f;
    if (f == NULL || n < 4 || reps < 1) {
        fprintf(stderr, "Uso: %s fb|bt|pd|rp|vp|il|2opt|mst n>=4 semilla reps ms\n", argv[0]);
        return EXIT_FAILURE;
    }

    Instancia *p = instancia_crear(n, semilla);
    int *ruta = reservar(n, sizeof *ruta);
    long long *t = reservar(reps, sizeof *t), coste = 0, inicio = ahora_ns();
    while (ahora_ns() - inicio < calentar) f(p, ruta);
    for (int r = 0; r < reps; r++) {
        long long t0 = ahora_ns();
        coste = f(p, ruta);
        t[r] = ahora_ns() - t0;
    }
    if (!ruta_valida(n, ruta) || coste_ruta(p, ruta) != coste) {
        fprintf(stderr, "Solucion incoherente\n");
        return EXIT_FAILURE;
    }
    qsort(t, reps, sizeof *t, comparar);
    printf("C,%s,%d,%d,%lld,%lld,%lld,%ld\n", clave, n, semilla, coste,
           t[reps / 2], t[0], memoria_pico_kb());
    free(t); free(ruta);
    instancia_liberar(p);
    return 0;
}
