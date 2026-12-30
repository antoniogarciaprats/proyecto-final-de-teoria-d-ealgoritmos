// Ejemplo 15. Fuerza bruta en paralelo: una tarea por cada primer cliente
#include "comun.hpp"
#include <algorithm>
#include <atomic>
#include <cstdio>
#include <numeric>
#include <thread>
#include <utility>

// Permuta v[nivel..n-1] arrastrando el coste acumulado; sin poda
static void permutar(const Instancia &p, Ruta &v, int nivel, int coste, int &mejor) {
    const int n = p.n();
    if (nivel == n) {
        mejor = std::min(mejor, coste + p(v[n - 1], 0));
        return;
    }
    for (int k = nivel; k < n; k++) {
        std::swap(v[nivel], v[k]);
        permutar(p, v, nivel + 1, coste + p(v[nivel - 1], v[nivel]), mejor);
        std::swap(v[nivel], v[k]);
    }
}

int main(int argc, char **argv) {
    int n = arg_entero(argc, argv, 1, 12);
    Instancia p(n, arg_entero(argc, argv, 2, 7));
    double base = 0;
    for (int hilos = 1; hilos <= 4; hilos *= 2) {
        std::vector<int> coste_tarea(n, INF);
        std::atomic<int> siguiente{1};             // reparto dinamico sin cerrojo
        auto trabajador = [&] {
            Ruta v(n);
            for (int primero; (primero = siguiente.fetch_add(1)) < n;) {
                std::iota(v.begin(), v.end(), 0);
                std::swap(v[1], v[primero]);
                int mejor = INF;                   // variable local: sin disputa
                permutar(p, v, 2, p(0, primero), mejor);
                coste_tarea[primero] = mejor;
            }
        };
        long long t = ahora_ns();
        std::vector<std::thread> equipo;
        for (int h = 0; h < hilos; h++) equipo.emplace_back(trabajador);
        for (auto &h : equipo) h.join();
        double ms = (ahora_ns() - t) / 1e6;
        if (hilos == 1) base = ms;
        int mejor = *std::min_element(coste_tarea.begin(), coste_tarea.end());
        std::printf("Trabajadores %d: coste %d, %9.1f ms, aceleracion %.2f\n", hilos, mejor,
                    ms, base / ms);
    }
}
