// Ejemplo 8. Mejora local 2-opt sobre la ruta del vecino mas proximo
#include "algoritmos.hpp"
#include <algorithm>
#include <cstdio>

static int pasadas, movimientos;

Ruta dos_opt(const Instancia &p) {
    const int n = p.n();
    Ruta r = vecino_desde(p, 0);
    pasadas = movimientos = 0;
    for (bool mejora = true; mejora;) {
        mejora = false;
        pasadas++;
        for (int i = 0; i < n - 2; i++)
            for (int j = i + 2; j < n; j++) {
                if (i == 0 && j == n - 1) continue;        // aristas contiguas
                int a = r[i], b = r[i + 1], c = r[j], d = r[(j + 1) % n];
                if (p(a, c) + p(b, d) >= p(a, b) + p(c, d)) continue;
                std::reverse(r.begin() + i + 1, r.begin() + j + 1);
                movimientos++;
                mejora = true;
            }
    }
    return r;
}

#ifndef SIN_MAIN
int main(int argc, char **argv) {
    int n = arg_entero(argc, argv, 1, 60);
    Instancia p(n, arg_entero(argc, argv, 2, 7));
    long long inicial = coste_ruta(p, vecino_desde(p, 0));
    long long t = ahora_ns();
    Ruta ruta = dos_opt(p);
    t = ahora_ns() - t;
    long long c = coste_ruta(p, ruta);
    std::printf("Vecino mas proximo: %lld\n", inicial);
    std::printf("Tras 2-opt: %lld  (%.2f %% menos)\n", c, 100.0 * (inicial - c) / inicial);
    std::printf("Pasadas: %d  movimientos: %d\n", pasadas, movimientos);
    std::printf("Comprobacion: %s\n", ruta_valida(n, ruta) ? "correcta" : "ERROR");
    std::printf("Tiempo: %.3f ms\n", t / 1e6);
}
#endif
