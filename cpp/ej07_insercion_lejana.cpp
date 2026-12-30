// Ejemplo 7. Heuristica voraz de insercion del mas lejano
#include "algoritmos.hpp"
#include <algorithm>
#include <cstdio>

static long long acumulado;

Ruta insercion_lejana(const Instancia &p) {
    const int n = p.n();
    std::vector<int> sig(n, 0), cerca(n);      // sucesor y distancia al ciclo
    std::vector<char> dentro(n, 0);
    for (int j = 0; j < n; j++) cerca[j] = p(0, j);
    dentro[0] = 1;                             // ciclo inicial: 0 -> 0
    acumulado = 0;
    for (int paso = 1; paso < n; paso++) {
        int c = -1;                            // seleccion: el mas alejado
        for (int j = 0; j < n; j++)
            if (!dentro[j] && (c < 0 || cerca[j] > cerca[c])) c = j;
        int pos = 0, aumento = INF, i = 0;     // insercion: el menor aumento
        do {
            int a = p(i, c) + p(c, sig[i]) - p(i, sig[i]);
            if (a < aumento) { aumento = a; pos = i; }
            i = sig[i];
        } while (i != 0);
        sig[c] = sig[pos];
        sig[pos] = c;
        dentro[c] = 1;
        acumulado += aumento;
        for (int j = 0; j < n; j++) cerca[j] = std::min(cerca[j], p(c, j));
    }
    Ruta ruta{0};
    for (int i = sig[0]; i != 0; i = sig[i]) ruta.push_back(i);
    return ruta;
}

#ifndef SIN_MAIN
int main(int argc, char **argv) {
    Instancia p(arg_entero(argc, argv, 1, 12), arg_entero(argc, argv, 2, 7));
    long long t = ahora_ns();
    Ruta ruta = insercion_lejana(p);
    t = ahora_ns() - t;
    std::cout << "Coste acumulado: " << acumulado << "  recalculado: "
              << coste_ruta(p, ruta) << "\nRuta: ";
    imprimir_ruta(ruta);
    std::printf("Tiempo: %.3f ms\n", t / 1e6);
}
#endif
