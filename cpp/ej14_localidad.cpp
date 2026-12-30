// Ejemplo 14. Localidad de memoria: recorrer una matriz por filas o por columnas
#include "comun.hpp"
#include <algorithm>
#include <cstdio>

static long long por_filas(const std::vector<int> &M, std::size_t n) {
    long long s = 0;
    for (std::size_t i = 0; i < n; i++)
        for (std::size_t j = 0; j < n; j++) s += M[i * n + j];
    return s;
}

static long long por_columnas(const std::vector<int> &M, std::size_t n) {
    long long s = 0;
    for (std::size_t j = 0; j < n; j++)
        for (std::size_t i = 0; i < n; i++) s += M[i * n + j];
    return s;
}

int main(int argc, char **argv) {
    int maximo = arg_entero(argc, argv, 1, 4096);
    std::printf("    n   ns/elem filas   ns/elem columnas   cociente\n");
    for (int n = 256; n <= maximo; n *= 2) {
        const std::size_t total = std::size_t(n) * n;
        std::vector<int> M(total);
        for (std::size_t k = 0; k < total; k++) M[k] = static_cast<int>(k % 1000);
        double filas = 1e18, columnas = 1e18;
        long long s1 = 0, s2 = 0;
        for (int r = 0; r < 5; r++) {                      // mejor de cinco
            long long t0 = ahora_ns();
            s1 = por_filas(M, n);
            long long t1 = ahora_ns();
            s2 = por_columnas(M, n);
            long long t2 = ahora_ns();
            filas = std::min(filas, double(t1 - t0));
            columnas = std::min(columnas, double(t2 - t1));
        }
        std::printf("%5d   %13.3f   %16.3f   %8.1f%s\n", n, filas / total,
                    columnas / total, columnas / filas, s1 == s2 ? "" : "  ERROR");
    }
}
