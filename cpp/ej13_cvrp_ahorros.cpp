// Ejemplo 13. Reparto con capacidad: algoritmo de los ahorros (voraz)
#include "comun.hpp"
#include <algorithm>
#include <cstdio>
#include <tuple>

struct Par { int ahorro, i, j; };

int main(int argc, char **argv) {
    int n = arg_entero(argc, argv, 1, 11), semilla = arg_entero(argc, argv, 2, 5);
    int Q = arg_entero(argc, argv, 3, 20);
    Instancia p(n, semilla);
    std::vector<int> dem = crear_demandas(n, semilla, 1, 9);
    long long t = ahora_ns();

    std::vector<Par> pares;
    for (int i = 1; i < n; i++)
        for (int j = i + 1; j < n; j++) pares.push_back({p(0, i) + p(0, j) - p(i, j), i, j});
    std::sort(pares.begin(), pares.end(), [](const Par &a, const Par &b) {
        return std::tie(b.ahorro, a.i, a.j) < std::tie(a.ahorro, b.i, b.j);
    });

    // Cada cliente empieza solo. rutas[r] guarda la secuencia de la ruta r
    std::vector<Ruta> rutas(n);
    std::vector<int> ruta_de(n), carga(dem);
    for (int i = 1; i < n; i++) { rutas[i] = {i}; ruta_de[i] = i; }
    int fusiones = 0;
    for (const auto &[ahorro, i, j] : pares) {
        if (ahorro <= 0) break;
        int a = ruta_de[i], b = ruta_de[j];
        if (a == b || carga[a] + carga[b] > Q) continue;
        Ruta &A = rutas[a], &B = rutas[b];
        bool extremo_i = A.front() == i || A.back() == i;
        bool extremo_j = B.front() == j || B.back() == j;
        if (!extremo_i || !extremo_j) continue;                  // punto interior
        if (A.back() != i) std::reverse(A.begin(), A.end());     // i al final de A
        if (B.front() != j) std::reverse(B.begin(), B.end());    // j al principio de B
        for (int c : B) ruta_de[c] = a;
        A.insert(A.end(), B.begin(), B.end());
        B.clear();
        carga[a] += carga[b];
        fusiones++;
    }

    int total = 0, camion = 1;
    for (int r = 1; r < n; r++) {
        const Ruta &A = rutas[r];
        if (A.empty()) continue;
        int d = p(0, A.front()) + p(A.back(), 0);
        for (std::size_t x = 0; x + 1 < A.size(); x++) d += p(A[x], A[x + 1]);
        total += d;
        std::printf("Camion %d: carga %2d, distancia %4d, ruta 0", camion++, carga[r], d);
        for (int c : A) std::printf("-%d", c);
        std::printf("-0\n");
    }
    std::printf("Fusiones: %d  coste total: %d\n", fusiones, total);
    std::printf("Tiempo: %.3f ms\n", (ahora_ns() - t) / 1e6);
}
