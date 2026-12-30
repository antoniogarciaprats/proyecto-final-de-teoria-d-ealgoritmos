// Ejemplo 1. Instancias reproducibles y validacion de rutas
#include "comun.hpp"
#include <iomanip>
#include <numeric>

int main(int argc, char **argv) {
    int n = arg_entero(argc, argv, 1, 6), semilla = arg_entero(argc, argv, 2, 7);

    std::minstd_rand g;                    // semilla por defecto: 1
    g.discard(9999);
    std::cout << "Valor 10000 de MINSTD: " << g() << '\n';

    Instancia p(n, semilla);
    std::cout << "Instancia n=" << n << " semilla=" << semilla << '\n';
    for (int i = 0; i < n; i++)
        std::cout << "  punto " << std::setw(2) << i << ": (" << std::setw(4) << p.x(i)
                  << ", " << std::setw(4) << p.y(i) << ")\n";

    std::cout << "Matriz de distancias:\n";
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) std::cout << std::setw(6) << p(i, j);
        std::cout << '\n';
    }

    Ruta ruta(n);
    std::iota(ruta.begin(), ruta.end(), 0);            // 0, 1, 2, ..., n-1
    std::cout << "Ruta: ";
    imprimir_ruta(ruta);
    std::cout << "Coste: " << coste_ruta(p, ruta)
              << "  valida: " << (ruta_valida(n, ruta) ? "si" : "no") << '\n';
    ruta.back() = 0;                       // error deliberado: repite el deposito
    std::cout << "Ruta alterada valida: " << (ruta_valida(n, ruta) ? "si" : "no") << '\n';
}
