// Ejemplo 4. Programacion dinamica de Bellman-Held-Karp
#include "algoritmos.hpp"
#include <algorithm>
#include <cstdio>

// T[S*m + j]: camino minimo 0 -> ... -> j+1 que visita justo los clientes de S
Ruta held_karp(const Instancia &p) {
    const int m = p.n() - 1;
    const std::size_t total = std::size_t{1} << m;
    std::vector<int> T(total * m, INF);
    auto t = [&](std::size_t S, int j) -> int & { return T[S * m + j]; };

    for (std::size_t S = 1; S < total; S++)
        for (int j = 0; j < m; j++) {
            if (!(S >> j & 1)) continue;
            const std::size_t R = S ^ (std::size_t{1} << j);     // S sin j
            int mejor = R == 0 ? p(0, j + 1) : INF;              // caso base
            for (int k = 0; k < m; k++)
                if (R >> k & 1) mejor = std::min(mejor, t(R, k) + p(k + 1, j + 1));
            t(S, j) = mejor;
        }

    // Cierre del ciclo y reconstruccion hacia atras, sin tabla de padres
    std::size_t S = total - 1;
    int ultimo = 0;
    for (int j = 1; j < m; j++)
        if (t(S, j) + p(j + 1, 0) < t(S, ultimo) + p(ultimo + 1, 0)) ultimo = j;
    Ruta ruta(m + 1, 0);
    for (int pos = m; pos >= 1; pos--) {
        ruta[pos] = ultimo + 1;
        const std::size_t R = S ^ (std::size_t{1} << ultimo);
        const int objetivo = t(S, ultimo);
        for (int k = 0; R && k < m; k++)
            if ((R >> k & 1) && t(R, k) + p(k + 1, ultimo + 1) == objetivo) {
                ultimo = k;
                break;
            }
        S = R;
    }
    return ruta;
}

#ifndef SIN_MAIN
int main(int argc, char **argv) {
    int n = arg_entero(argc, argv, 1, 14);
    Instancia p(n, arg_entero(argc, argv, 2, 7));
    long long t = ahora_ns();
    Ruta ruta = held_karp(p);
    t = ahora_ns() - t;
    long long celdas = static_cast<long long>(n - 1) << (n - 1);
    std::cout << "Tabla: " << celdas << " celdas, " << celdas * 4 << " bytes\n"
              << "Coste optimo: " << coste_ruta(p, ruta) << "\nRuta: ";
    imprimir_ruta(ruta);
    std::printf("Tiempo: %.3f ms\n", t / 1e6);
}
#endif
