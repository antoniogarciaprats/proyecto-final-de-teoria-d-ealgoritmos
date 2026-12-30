/* comun.h - Biblioteca comun del proyecto (Modulo 9) */
#ifndef COMUN_H
#define COMUN_H

#include <stddef.h>
#include <stdint.h>

#define INF 1000000000            /* "infinito": cabe en int y admite una suma */

typedef struct {
    int  n;                       /* numero de puntos; el 0 es el deposito     */
    int *x, *y;                   /* coordenadas de cada punto                 */
    int *d;                       /* matriz n x n aplanada por filas           */
} Instancia;

static inline int dist(const Instancia *p, int i, int j) {
    return p->d[(size_t)i * p->n + j];
}

/* Generador de numeros e instancias */
uint32_t   azar(uint32_t *estado);
int        azar_entre(uint32_t *estado, int a, int b);
Instancia *instancia_crear(int n, uint32_t semilla);
void       instancia_liberar(Instancia *p);
int       *demandas_crear(int n, uint32_t semilla, int minimo, int maximo);

/* Rutas */
long long coste_ruta(const Instancia *p, const int *ruta);
int       ruta_valida(int n, const int *ruta);
void      imprimir_ruta(int n, const int *ruta);
long long vecino_desde(const Instancia *p, int inicio, int *ruta);

/* Medicion y utilidades */
long long ahora_ns(void);
long      memoria_pico_kb(void);
int       arg_entero(int argc, char **argv, int pos, int defecto);
void     *reservar(size_t cuantos, size_t tam);

#endif
