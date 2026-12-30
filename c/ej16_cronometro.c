/* Ejemplo 16. Arnes de medicion: calentamiento, repeticiones y estadisticos */
#include "comun.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

typedef long long (*Tarea)(void *contexto);
typedef struct { double minimo, q1, mediana, q3, media, desviacion; } Resumen;

static volatile long long sumidero;       /* impide eliminar calculos "inutiles" */

static int comparar(const void *a, const void *b) {
    double x = *(const double *)a, y = *(const double *)b;
    return (x > y) - (x < y);
}

static double cuantil(const double *v, int n, double q) {      /* v ordenado    */
    double pos = q * (n - 1);
    int i = (int)pos;
    return i + 1 < n ? v[i] + (pos - i) * (v[i + 1] - v[i]) : v[i];
}

/* Ejecuta la tarea (descartar + n) veces; tiempos en milisegundos */
static Resumen medir(Tarea tarea, void *contexto, int descartar, int n) {
    double *v = reservar(n, sizeof *v), suma = 0, cuadrados = 0;
    for (int i = 0; i < descartar; i++) sumidero += tarea(contexto);
    for (int i = 0; i < n; i++) {
        long long t = ahora_ns();
        sumidero += tarea(contexto);
        v[i] = (ahora_ns() - t) / 1e6;
        suma += v[i];
    }
    double media = suma / n;
    for (int i = 0; i < n; i++) cuadrados += (v[i] - media) * (v[i] - media);
    qsort(v, n, sizeof *v, comparar);
    Resumen r = { v[0], cuantil(v, n, 0.25), cuantil(v, n, 0.5), cuantil(v, n, 0.75),
                  media, n > 1 ? sqrt(cuadrados / (n - 1)) : 0 };
    free(v);
    return r;
}

typedef struct { const Instancia *p; int *ruta; } Contexto;

static long long tarea_vecino(void *c) {
    Contexto *x = c;
    return vecino_desde(x->p, 0, x->ruta);
}

int main(int argc, char **argv) {
    int n = arg_entero(argc, argv, 1, 500), reps = arg_entero(argc, argv, 2, 31);
    Instancia *p = instancia_crear(n, 7);
    Contexto c = { p, reservar(n, sizeof(int)) };
    printf("Vecino mas proximo, n=%d, %d repeticiones (ms)\n", n, reps);
    printf("calent.   minimo       q1  mediana       q3    media  desv.tip.\n");
    int descartes[] = { 0, 200 };
    for (int k = 0; k < 2; k++) {
        Resumen r = medir(tarea_vecino, &c, descartes[k], reps);
        printf("%7d %8.4f %8.4f %8.4f %8.4f %8.4f   %8.4f\n", descartes[k], r.minimo,
               r.q1, r.mediana, r.q3, r.media, r.desviacion);
    }
    free(c.ruta);
    instancia_liberar(p);
    return 0;
}
