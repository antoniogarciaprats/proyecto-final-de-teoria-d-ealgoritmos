/* comun.c - Implementacion de la biblioteca comun */
#define _POSIX_C_SOURCE 200809L   /* habilita clock_gettime en <time.h> */
#include "comun.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

/* calloc con comprobacion: el programa nunca sigue con un puntero nulo */
void *reservar(size_t cuantos, size_t tam) {
    void *p = calloc(cuantos ? cuantos : 1, tam);
    if (p == NULL) {
        fprintf(stderr, "Memoria insuficiente (%zu x %zu bytes)\n", cuantos, tam);
        exit(EXIT_FAILURE);
    }
    return p;
}

/* Generador congruencial MINSTD: x <- 48271 x mod (2^31 - 1) */
uint32_t azar(uint32_t *estado) {
    *estado = (uint32_t)(((uint64_t)*estado * 48271u) % 2147483647u);
    return *estado;
}

int azar_entre(uint32_t *estado, int a, int b) {
    return a + (int)(azar(estado) % (uint32_t)(b - a + 1));
}

Instancia *instancia_crear(int n, uint32_t semilla) {
    Instancia *p = reservar(1, sizeof *p);
    p->n = n;
    p->x = reservar(n, sizeof *p->x);
    p->y = reservar(n, sizeof *p->y);
    p->d = reservar((size_t)n * n, sizeof *p->d);
    uint32_t s = semilla;
    for (int i = 0; i < n; i++) {
        p->x[i] = azar_entre(&s, 0, 1000);
        p->y[i] = azar_entre(&s, 0, 1000);
    }
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) {
            double dx = p->x[i] - p->x[j], dy = p->y[i] - p->y[j];
            p->d[(size_t)i * n + j] = (int)(sqrt(dx * dx + dy * dy) + 0.5);
        }
    return p;
}

void instancia_liberar(Instancia *p) {
    if (p == NULL) return;
    free(p->x); free(p->y); free(p->d);
    free(p);
}

int *demandas_crear(int n, uint32_t semilla, int minimo, int maximo) {
    int *q = reservar(n, sizeof *q);
    uint32_t s = semilla + 1000;
    for (int i = 1; i < n; i++) q[i] = azar_entre(&s, minimo, maximo);
    return q;                                  /* q[0] = 0: es el deposito */
}

long long coste_ruta(const Instancia *p, const int *ruta) {
    long long total = 0;
    for (int i = 0; i + 1 < p->n; i++) total += dist(p, ruta[i], ruta[i + 1]);
    return total + dist(p, ruta[p->n - 1], ruta[0]);
}

int ruta_valida(int n, const int *ruta) {
    char *visto = reservar(n, 1);
    int ok = 1;
    for (int i = 0; i < n && ok; i++) {
        if (ruta[i] < 0 || ruta[i] >= n || visto[ruta[i]]) ok = 0;
        else visto[ruta[i]] = 1;
    }
    free(visto);
    return ok;
}

void imprimir_ruta(int n, const int *ruta) {
    for (int i = 0; i < n; i++) printf("%d-", ruta[i]);
    printf("%d\n", ruta[0]);
}

/* Vecino mas proximo desde 'inicio'. Deja la ruta completa y devuelve su coste */
long long vecino_desde(const Instancia *p, int inicio, int *ruta) {
    int n = p->n, actual = inicio;
    char *visto = reservar(n, 1);
    visto[inicio] = 1;
    ruta[0] = inicio;
    for (int k = 1; k < n; k++) {
        int mejor = -1;
        for (int j = 0; j < n; j++)
            if (!visto[j] && (mejor < 0 || dist(p, actual, j) < dist(p, actual, mejor)))
                mejor = j;
        visto[mejor] = 1;
        ruta[k] = actual = mejor;
    }
    free(visto);
    return coste_ruta(p, ruta);
}

long long ahora_ns(void) {
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return (long long)t.tv_sec * 1000000000LL + t.tv_nsec;
}

/* Maximo de memoria residente (KiB) segun /proc; -1 si no esta disponible */
long memoria_pico_kb(void) {
    FILE *f = fopen("/proc/self/status", "r");
    if (f == NULL) return -1;
    char linea[256];
    long kb = -1;
    while (fgets(linea, sizeof linea, f))
        if (sscanf(linea, "VmHWM: %ld", &kb) == 1) break;
    fclose(f);
    return kb;
}

int arg_entero(int argc, char **argv, int pos, int defecto) {
    return argc > pos ? atoi(argv[pos]) : defecto;
}
