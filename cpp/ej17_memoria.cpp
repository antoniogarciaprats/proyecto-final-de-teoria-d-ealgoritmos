// Ejemplo 17. Memoria prevista y memoria medida para la tabla de Held-Karp
#include "comun.hpp"
#include <cstdio>
#include <numeric>

int main(int argc, char **argv) {
    int maximo = arg_entero(argc, argv, 1, 22);
    long base = memoria_pico_kb();
    std::printf("Memoria residente inicial: %ld KiB\n", base);
    std::printf(" n   prevista (KiB)   medida (KiB)   medida/prevista\n");
    for (int n = 14; n <= maximo; n += 2) {
        std::size_t celdas = std::size_t(n - 1) << (n - 1);
        double prevista = celdas * sizeof(int) / 1024.0;
        std::vector<int> T(celdas);                  // reserva e inicializa a cero
        std::iota(T.begin(), T.end(), 0);
        long medida = memoria_pico_kb() - base;
        std::printf("%2d   %14.0f   %12ld   %15.2f\n", n, prevista, medida,
                    medida / prevista);
        if (T.back() != static_cast<int>(celdas - 1)) return 1;
    }                                                // el destructor libera T aqui
}
