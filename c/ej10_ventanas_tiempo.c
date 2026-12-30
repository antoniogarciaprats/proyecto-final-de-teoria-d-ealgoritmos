/* Ejemplo 10. Ruta con ventanas de tiempo: programacion dinamica (S, j) */
#include "comun.h"
#include <stdio.h>
#include <stdlib.h>

#define SERVICIO 10                       /* minutos de descarga en cada cliente */

/* Ventanas alrededor de una ruta de referencia, para garantizar factibilidad */
static void crear_ventanas(const Instancia *p, uint32_t semilla, int *a, int *b) {
    int n = p->n, t = 0;
    int *ref = reservar(n, sizeof *ref);
    vecino_desde(p, 0, ref);
    uint32_t s = semilla + 2000;
    a[0] = 0;
    b[0] = INF;
    for (int k = 1; k < n; k++) {
        int j = ref[k];
        t += dist(p, ref[k - 1], j);
        a[j] = t - azar_entre(&s, 0, 80);
        if (a[j] < 0) a[j] = 0;
        b[j] = t + azar_entre(&s, 50, 600);
        t += SERVICIO;
    }
    free(ref);
}

int main(int argc, char **argv) {
    int n = arg_entero(argc, argv, 1, 12), semilla = arg_entero(argc, argv, 2, 5);
    Instancia *p = instancia_crear(n, semilla);
    int m = n - 1, *a = reservar(n, sizeof *a), *b = reservar(n, sizeof *b);
    crear_ventanas(p, semilla, a, b);
    long long reloj = ahora_ns();

    /* T[S*m+j]: instante mas temprano de INICIO de servicio en j+1 tras servir S */
    size_t total = (size_t)1 << m;
    int *T = reservar(total * m, sizeof *T);
    long long factibles = 0;
    for (size_t S = 1; S < total; S++)
        for (int j = 0; j < m; j++) {
            T[S * m + j] = INF;
            if (!(S >> j & 1)) continue;
            size_t R = S ^ ((size_t)1 << j);
            int llegada = R ? INF : dist(p, 0, j + 1);
            for (int k = 0; k < m; k++)
                if ((R >> k & 1) && T[R * m + k] < INF) {
                    int t = T[R * m + k] + SERVICIO + dist(p, k + 1, j + 1);
                    if (t < llegada) llegada = t;
                }
            if (llegada > b[j + 1]) continue;             /* fuera de ventana   */
            T[S * m + j] = llegada < a[j + 1] ? a[j + 1] : llegada;   /* espera */
            factibles++;
        }

    int fin = INF, ultimo = 0;
    for (int j = 0; j < m; j++) {
        int t = T[(total - 1) * m + j];
        if (t < INF && t + SERVICIO + dist(p, j + 1, 0) < fin) {
            fin = t + SERVICIO + dist(p, j + 1, 0);
            ultimo = j;
        }
    }
    printf("Estados factibles: %lld de %lld\n", factibles, (long long)m << (m - 1));
    if (fin == INF) {
        printf("No existe ninguna ruta que respete las ventanas\n");
    } else {
        int *ruta = reservar(n, sizeof *ruta);
        size_t S = total - 1;
        for (int pos = m; pos >= 1; pos--) {              /* marcha atras       */
            ruta[pos] = ultimo + 1;
            size_t R = S ^ ((size_t)1 << ultimo);
            int siguiente = -1, mejor = INF;
            for (int k = 0; k < m; k++)
                if ((R >> k & 1) && T[R * m + k] < INF) {
                    int t = T[R * m + k] + SERVICIO + dist(p, k + 1, ultimo + 1);
                    if (t < mejor) { mejor = t; siguiente = k; }
                }
            S = R;
            ultimo = siguiente;
        }
        printf("Regreso al deposito: %d\nRuta: ", fin);
        imprimir_ruta(n, ruta);
        printf("cliente  ventana        llega  espera  inicia\n");
        int t = -SERVICIO;
        for (int k = 1; k < n; k++) {
            int j = ruta[k], llega = t + SERVICIO + dist(p, ruta[k - 1], j);
            t = llega < a[j] ? a[j] : llega;
            printf("%7d  [%4d, %4d]  %5d  %6d  %6d\n", j, a[j], b[j], llega, t - llega, t);
        }
        free(ruta);
    }
    printf("Tiempo: %.3f ms\n", (ahora_ns() - reloj) / 1e6);
    free(T); free(a); free(b);
    instancia_liberar(p);
    return 0;
}
