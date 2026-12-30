// Ejemplo 12. Reparto con flota de capacidad limitada: solucion exacta
#include "comun.hpp"
#include <algorithm>
#include <cstdio>

int main(int argc, char **argv) {
    int n = arg_entero(argc, argv, 1, 11), semilla = arg_entero(argc, argv, 2, 5);
    int Q = arg_entero(argc, argv, 3, 20);
    const int m = n - 1;
    Instancia p(n, semilla);
    std::vector<int> dem = crear_demandas(n, semilla, 1, 9);
    const std::size_t total = std::size_t{1} << m;
    long long t = ahora_ns();

    // Fase 1: Held-Karp para TODOS los subconjuntos; ciclo[S] = mejor vuelta
    std::vector<int> T(total * m, INF), ciclo(total, INF), carga(total, 0);
    for (std::size_t S = 1; S < total; S++)
        for (int j = 0; j < m; j++) {
            if (!(S >> j & 1)) continue;
            std::size_t R = S ^ (std::size_t{1} << j);
            carga[S] = carga[R] + dem[j + 1];
            int c = R ? INF : p(0, j + 1);
            for (int k = 0; k < m; k++)
                if (R >> k & 1) c = std::min(c, T[R * m + k] + p(k + 1, j + 1));
            T[S * m + j] = c;
            ciclo[S] = std::min(ciclo[S], c + p(j + 1, 0));
        }

    // Fase 2: F[S] = coste minimo de atender S con camiones de capacidad Q
    std::vector<int> F(total, INF);
    std::vector<std::size_t> corte(total, 0);
    F[0] = 0;
    long long probados = 0;
    for (std::size_t S = 1; S < total; S++) {
        const std::size_t bajo = S & (~S + 1);     // cliente de menor indice
        for (std::size_t A = S; A; A = (A - 1) & S) {   // submascaras no vacias
            if (!(A & bajo)) continue;             // evita repetir particiones
            probados++;
            if (carga[A] > Q || F[S ^ A] == INF) continue;
            if (ciclo[A] + F[S ^ A] < F[S]) {
                F[S] = ciclo[A] + F[S ^ A];
                corte[S] = A;
            }
        }
    }

    std::printf("Clientes: %d  capacidad: %d  demanda total: %d\n", m, Q, carga[total - 1]);
    std::printf("Subconjuntos probados: %lld\n", probados);
    std::printf("Coste optimo de la flota: %d\n", F[total - 1]);
    int camion = 1;
    for (std::size_t S = total - 1; S && F[S] < INF; S ^= corte[S]) {
        std::size_t A = corte[S];
        std::printf("Camion %d: carga %2d, distancia %4d, clientes", camion++, carga[A],
                    ciclo[A]);
        for (int j = 0; j < m; j++) if (A >> j & 1) std::printf(" %d", j + 1);
        std::printf("\n");
    }
    std::printf("Tiempo: %.3f ms\n", (ahora_ns() - t) / 1e6);
}
