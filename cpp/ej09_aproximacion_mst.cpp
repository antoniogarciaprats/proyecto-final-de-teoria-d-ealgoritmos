// Ejemplo 9. 2-aproximacion basada en el arbol de recubrimiento minimo
#include "algoritmos.hpp"
#include <cstdio>
#include <stack>

static long long peso_mst;

Ruta aproximacion_mst(const Instancia &p) {
    const int n = p.n();
    std::vector<int> padre(n, 0), cerca(n);
    std::vector<char> dentro(n, 0);
    for (int j = 0; j < n; j++) cerca[j] = p(0, j);
    dentro[0] = 1;
    peso_mst = 0;
    std::vector<std::vector<int>> hijos(n);
    for (int k = 1; k < n; k++) {                      // Prim en O(n^2)
        int u = -1;
        for (int j = 0; j < n; j++)
            if (!dentro[j] && (u < 0 || cerca[j] < cerca[u])) u = j;
        dentro[u] = 1;
        peso_mst += cerca[u];
        for (int j = 0; j < n; j++)
            if (!dentro[j] && p(u, j) < cerca[j]) { cerca[j] = p(u, j); padre[j] = u; }
    }
    for (int j = n - 1; j >= 1; j--) hijos[padre[j]].push_back(j);
    // Recorrido en preorden: los hijos se apilan de mayor a menor indice
    Ruta ruta;
    std::stack<int> pila({0});
    while (!pila.empty()) {
        int u = pila.top();
        pila.pop();
        ruta.push_back(u);
        for (int h : hijos[u]) pila.push(h);
    }
    return ruta;
}

#ifndef SIN_MAIN
int main(int argc, char **argv) {
    Instancia p(arg_entero(argc, argv, 1, 12), arg_entero(argc, argv, 2, 7));
    long long t = ahora_ns();
    Ruta ruta = aproximacion_mst(p);
    t = ahora_ns() - t;
    long long c = coste_ruta(p, ruta);
    std::printf("Peso del arbol: %lld  (cota inferior del optimo)\n", peso_mst);
    std::printf("Coste de la ruta: %lld  (%.3f veces el arbol)\nRuta: ", c,
                static_cast<double>(c) / peso_mst);
    imprimir_ruta(ruta);
    std::printf("Tiempo: %.3f ms\n", t / 1e6);
}
#endif
