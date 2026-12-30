/* Ejemplo 5. Ramificacion y poda: cota por arbol minimo y penalizaciones */
#include "algoritmos.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int cota, nivel, coste;          /* cota inferior, puntos fijados y acumulado */
    long long id;                    /* orden de creacion: desempate estable      */
    unsigned char ruta[];            /* miembro flexible: n visitas               */
} Nodo;

static long long generados, max_vivos;
static int cota_raiz;

/* ---- monticulo binario de punteros a nodo ---- */
typedef struct { Nodo **v; size_t n, cap; } Monticulo;

static int menor(const Nodo *a, const Nodo *b) {
    if (a->cota != b->cota) return a->cota < b->cota;
    if (a->nivel != b->nivel) return a->nivel > b->nivel;
    return a->id < b->id;
}

static void meter(Monticulo *q, Nodo *x) {
    if (q->n == q->cap) {
        q->cap = q->cap ? q->cap * 2 : 1024;
        q->v = realloc(q->v, q->cap * sizeof *q->v);
        if (q->v == NULL) { fprintf(stderr, "Memoria insuficiente\n"); exit(1); }
    }
    size_t i = q->n++;
    while (i > 0 && menor(x, q->v[(i - 1) / 2])) {
        q->v[i] = q->v[(i - 1) / 2];
        i = (i - 1) / 2;
    }
    q->v[i] = x;
}

static Nodo *sacar(Monticulo *q) {
    Nodo *cima = q->v[0], *x = q->v[--q->n];
    size_t i = 0, h;
    while ((h = 2 * i + 1) < q->n) {
        if (h + 1 < q->n && menor(q->v[h + 1], q->v[h])) h++;
        if (!menor(q->v[h], x)) break;
        q->v[i] = q->v[h];
        i = h;
    }
    q->v[i] = x;
    return cima;
}

/* Prim sobre los m puntos de vs. Si grado != NULL acumula el grado de cada uno */
static int arbol_minimo(const int *w, int n, const int *vs, int m, int *grado) {
    int cerca[256], padre[256], total = 0;
    char dentro[256] = { 0 };
    for (int j = 0; j < m; j++) { cerca[j] = INF; padre[j] = 0; }
    cerca[0] = 0;
    for (int k = 0; k < m; k++) {
        int u = -1;
        for (int j = 0; j < m; j++)
            if (!dentro[j] && (u < 0 || cerca[j] < cerca[u])) u = j;
        dentro[u] = 1;
        total += cerca[u];
        if (grado && k > 0) { grado[vs[u]]++; grado[vs[padre[u]]]++; }
        for (int j = 0; j < m; j++) {
            int c = w[vs[u] * n + vs[j]];
            if (!dentro[j] && c < cerca[j]) { cerca[j] = c; padre[j] = u; }
        }
    }
    return total;
}

/* Ascenso de subgradiente sobre 1-arboles (Held y Karp). Escribe en w los pesos
   d(i,j) + pi_i + pi_j y devuelve 2 * suma(pi), lo que se encarece toda ruta.   */
static int penalizar(const Instancia *p, int superior, int iteraciones, int *w) {
    int n = p->n, sin_mejora = 0, mejor = -INF;
    int *pi = reservar(n, sizeof(int)), *mejor_pi = reservar(n, sizeof(int));
    int *grado = reservar(n, sizeof(int)), *vs = reservar(n, sizeof(int));
    double lambda = 1.0;
    for (int i = 1; i < n; i++) vs[i - 1] = i;
    for (int it = 0; it <= iteraciones; it++) {
        int suma = 0;
        for (int i = 0; i < n; i++) {
            suma += 2 * pi[i];
            grado[i] = 0;
            for (int j = 0; j < n; j++)
                w[i * n + j] = i == j ? 0 : dist(p, i, j) + pi[i] + pi[j];
        }
        int total = arbol_minimo(w, n, vs, n - 1, grado) - suma;
        int a = -1, b = -1;                       /* dos aristas mas baratas de 0 */
        for (int j = 1; j < n; j++) {
            if (a < 0 || w[j] < w[a]) { b = a; a = j; }
            else if (b < 0 || w[j] < w[b]) b = j;
        }
        total += w[a] + w[b];
        grado[0] = 2; grado[a]++; grado[b]++;
        if (total > mejor) {
            mejor = total;
            sin_mejora = 0;
            memcpy(mejor_pi, pi, n * sizeof(int));
        } else if (++sin_mejora == 10) { lambda /= 2; sin_mejora = 0; }
        int norma = 0;
        for (int i = 0; i < n; i++) norma += (grado[i] - 2) * (grado[i] - 2);
        if (norma == 0) break;                    /* el 1-arbol ya es una ruta    */
        double paso = lambda * (1.02 * superior - total) / norma;
        for (int i = 0; i < n; i++) pi[i] += (int)floor(paso * (grado[i] - 2) + 0.5);
    }
    int suma = 0;
    for (int i = 0; i < n; i++) {
        suma += 2 * mejor_pi[i];
        for (int j = 0; j < n; j++)
            w[i * n + j] = i == j ? 0 : dist(p, i, j) + mejor_pi[i] + mejor_pi[j];
    }
    cota_raiz = mejor;
    free(pi); free(mejor_pi); free(grado); free(vs);
    return suma;
}

static long long resolver(const Instancia *p, int *ruta, int iteraciones) {
    int n = p->n;
    int *w = reservar((size_t)n * n, sizeof *w), *vs = reservar(n, sizeof *vs);
    int superior = (int)vecino_desde(p, 0, ruta);     /* primera solucion factible */
    int extra = penalizar(p, superior, iteraciones, w);
    int mejor = superior + extra;                     /* coste en la escala de w   */
    size_t tam = sizeof(Nodo) + n;
    Monticulo q = { 0 };
    Nodo *raiz = reservar(1, tam);                    /* ruta[0] = 0               */
    raiz->nivel = 1;
    raiz->cota = cota_raiz + extra;                   /* ningun hijo la rebaja     */
    meter(&q, raiz);
    generados = max_vivos = 1;

    while (q.n > 0) {
        Nodo *x = sacar(&q);
        if (x->cota >= mejor) { free(x); break; }     /* ningun vivo puede mejorar */
        char visto[256] = { 0 };
        for (int k = 0; k < x->nivel; k++) visto[x->ruta[k]] = 1;
        int actual = x->ruta[x->nivel - 1];
        for (int j = 1; j < n; j++) {
            if (visto[j]) continue;
            generados++;
            int coste = x->coste + w[actual * n + j];
            if (x->nivel == n - 1) {                  /* hoja: cerrar el ciclo     */
                if (coste + w[j * n] < mejor) {
                    mejor = coste + w[j * n];
                    for (int k = 0; k < n - 1; k++) ruta[k] = x->ruta[k];
                    ruta[n - 1] = j;
                }
                continue;
            }
            int m = 0, vuelta = INF;                  /* arista de regreso minima  */
            vs[m++] = j;
            for (int k = 1; k < n; k++)
                if (!visto[k] && k != j) {
                    vs[m++] = k;
                    if (w[k * n] < vuelta) vuelta = w[k * n];
                }
            int cota = coste + arbol_minimo(w, n, vs, m, NULL) + vuelta;
            if (cota < x->cota) cota = x->cota;
            if (cota >= mejor) continue;              /* poda                      */
            Nodo *h = reservar(1, tam);
            memcpy(h, x, tam);
            h->ruta[h->nivel++] = (unsigned char)j;
            h->coste = coste;
            h->cota = cota;
            h->id = generados;
            meter(&q, h);
        }
        if ((long long)q.n > max_vivos) max_vivos = q.n;
        free(x);
    }
    for (size_t k = 0; k < q.n; k++) free(q.v[k]);
    free(q.v); free(w); free(vs);
    return mejor - extra;
}

long long ramificacion_poda(const Instancia *p, int *ruta) {
    return resolver(p, ruta, 100);
}

#ifndef SIN_MAIN
int main(int argc, char **argv) {
    int n = arg_entero(argc, argv, 1, 12);
    Instancia *p = instancia_crear(n, arg_entero(argc, argv, 2, 7));
    int *ruta = reservar(n, sizeof *ruta);
    long long t = ahora_ns();
    for (int it = 0; it <= 100; it += 100) {
        long long c = resolver(p, ruta, it);
        printf("Iteraciones %3d: coste %lld, cota raiz %d, generados %lld, vivos %lld\n",
               it, c, cota_raiz, generados, max_vivos);
    }
    printf("Ruta: ");
    imprimir_ruta(n, ruta);
    printf("Tiempo: %.3f ms\n", (ahora_ns() - t) / 1e6);
    free(ruta);
    instancia_liberar(p);
    return 0;
}
#endif
