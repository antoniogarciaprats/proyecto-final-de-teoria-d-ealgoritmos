// Ejemplo 2. Fuerza bruta: evalua las (n-1)! rutas posibles
#include "algoritmos.hpp"
#include <algorithm>
#include <cstdio>
#include <numeric>

static long long evaluadas;

Ruta fuerza_bruta(const Instancia &p) {
    Ruta v(p.n());
    std::iota(v.begin(), v.end(), 0);                  // v[0] = 0 queda fijo
    Ruta mejor_ruta = v;
    long long mejor = INF;
    evaluadas = 0;
    do {
        long long c = coste_ruta(p, v);
        evaluadas++;
        if (c < mejor) {
            mejor = c;
            mejor_ruta = v;
        }
    } while (std::next_permutation(v.begin() + 1, v.end()));
    return mejor_ruta;
}

#ifndef SIN_MAIN
int main(int argc, char **argv) {
    Instancia p(arg_entero(argc, argv, 1, 9), arg_entero(argc, argv, 2, 7));
    long long t = ahora_ns();
    Ruta ruta = fuerza_bruta(p);
    t = ahora_ns() - t;
    std::cout << "Rutas evaluadas: " << evaluadas << '\n'
              << "Coste optimo: " << coste_ruta(p, ruta) << "\nRuta: ";
    imprimir_ruta(ruta);
    std::printf("Tiempo: %.3f ms\n", t / 1e6);
}
#endif
