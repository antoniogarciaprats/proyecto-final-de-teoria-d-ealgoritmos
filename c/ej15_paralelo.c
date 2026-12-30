/* Ejemplo 15. Fuerza bruta en paralelo: una tarea por cada primer cliente */
#include "comun.h"
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const Instancia *p;
static int siguiente;                          /* proxima tarea sin repartir     */
static pthread_mutex_t cerrojo = PTHREAD_MUTEX_INITIALIZER;
static int *coste_tarea;                       /* resultado de cada tarea        */

/* Permuta v[nivel..n-1] arrastrando el coste acumulado; sin poda */
static void permutar(int *v, int nivel, int coste, int *mejor) {
    int n = p->n;
    if (nivel == n) {
        int c = coste + dist(p, v[n - 1], 0);
        if (c < *mejor) *mejor = c;
        return;
    }
    for (int k = nivel; k < n; k++) {
        int t = v[nivel]; v[nivel] = v[k]; v[k] = t;
        permutar(v, nivel + 1, coste + dist(p, v[nivel - 1], v[nivel]), mejor);
        t = v[nivel]; v[nivel] = v[k]; v[k] = t;
    }
}

static void *trabajador(void *arg) {
    (void)arg;
    int n = p->n, *v = reservar(n, sizeof *v);
    for (;;) {
        pthread_mutex_lock(&cerrojo);          /* seccion critica minima         */
        int primero = siguiente++;
        pthread_mutex_unlock(&cerrojo);
        if (primero >= n) break;
        for (int i = 0; i < n; i++) v[i] = i;
        v[1] = primero;
        v[primero] = 1;
        int mejor = INF;                       /* variable local: sin disputa    */
        permutar(v, 2, dist(p, 0, primero), &mejor);
        coste_tarea[primero] = mejor;
    }
    free(v);
    return NULL;
}

int main(int argc, char **argv) {
    int n = arg_entero(argc, argv, 1, 12);
    Instancia *ins = instancia_crear(n, arg_entero(argc, argv, 2, 7));
    p = ins;
    coste_tarea = reservar(n, sizeof(int));
    double base = 0;
    for (int hilos = 1; hilos <= 4; hilos *= 2) {
        pthread_t id[4];
        siguiente = 1;
        long long t = ahora_ns();
        for (int h = 0; h < hilos; h++)
            if (pthread_create(&id[h], NULL, trabajador, NULL) != 0) {
                perror("pthread_create");
                return EXIT_FAILURE;
            }
        for (int h = 0; h < hilos; h++) pthread_join(id[h], NULL);
        double ms = (ahora_ns() - t) / 1e6;
        if (hilos == 1) base = ms;
        int mejor = INF;                       /* reduccion final                */
        for (int j = 1; j < n; j++) if (coste_tarea[j] < mejor) mejor = coste_tarea[j];
        printf("Trabajadores %d: coste %d, %9.1f ms, aceleracion %.2f\n",
               hilos, mejor, ms, base / ms);
    }
    free(coste_tarea);
    instancia_liberar(ins);
    return 0;
}
