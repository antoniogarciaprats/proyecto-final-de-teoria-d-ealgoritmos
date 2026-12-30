// Ejemplo 6. Heuristica voraz del vecino mas proximo con arranque multiple
#include "algoritmos.hpp"
#include <algorithm>
#include <cstdio>

Ruta vecino_proximo(const Instancia &p) { return vecino_desde(p, 0); }

#ifndef SIN_MAIN
int main(int argc, char **argv) {
    int n = arg_entero(argc, argv, 1, 12);
    Instancia p(n, arg_entero(argc, argv, 2, 7));
    long long t = ahora_ns(), minimo = INF, maximo = 0, suma = 0;
    int origen = 0;
    Ruta mejor;
    std::printf("Desde el deposito: %lld\n", coste_ruta(p, vecino_proximo(p)));
    for (int s = 0; s < n; s++) {
        Ruta r = vecino_desde(p, s);
        long long c = coste_ruta(p, r);
        suma += c;
        maximo = std::max(maximo, c);
        if (c < minimo) { minimo = c; origen = s; mejor = r; }
    }
    // Gira el ciclo para que comience en el deposito (no altera su coste)
    std::rotate(mejor.begin(), std::find(mejor.begin(), mejor.end(), 0), mejor.end());
    std::printf("Arranque multiple: mejor %lld (origen %d), peor %lld, media %.1f\nRuta: ",
                minimo, origen, maximo, static_cast<double>(suma) / n);
    imprimir_ruta(mejor);
    std::printf("Tiempo: %.3f ms\n", (ahora_ns() - t) / 1e6);
}
#endif
