// comun.hpp - Biblioteca comun del proyecto (Modulo 9), solo cabecera
#pragma once
#include <chrono>
#include <cmath>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <random>
#include <string>
#include <vector>

constexpr int INF = 1'000'000'000;   // "infinito": cabe en int y admite una suma
using Ruta = std::vector<int>;

// a + g() mod (b-a+1). No se usa std::uniform_int_distribution porque su
// algoritmo depende de la implementacion y romperia la reproducibilidad.
inline int azar_entre(std::minstd_rand &g, int a, int b) {
    return a + static_cast<int>(g() % static_cast<unsigned>(b - a + 1));
}

class Instancia {
public:
    Instancia(int n, unsigned semilla) : n_(n), x_(n), y_(n), d_(std::size_t(n) * n) {
        std::minstd_rand g(semilla);
        for (int i = 0; i < n; i++) {
            x_[i] = azar_entre(g, 0, 1000);
            y_[i] = azar_entre(g, 0, 1000);
        }
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++) {
                double dx = x_[i] - x_[j], dy = y_[i] - y_[j];
                d_[std::size_t(i) * n + j] = int(std::sqrt(dx * dx + dy * dy) + 0.5);
            }
    }
    int n() const { return n_; }
    int x(int i) const { return x_[i]; }
    int y(int i) const { return y_[i]; }
    int operator()(int i, int j) const { return d_[std::size_t(i) * n_ + j]; }

private:
    int n_;                          // numero de puntos; el 0 es el deposito
    std::vector<int> x_, y_, d_;     // coordenadas y matriz aplanada por filas
};

inline std::vector<int> crear_demandas(int n, unsigned semilla, int minimo, int maximo) {
    std::minstd_rand g(semilla + 1000);
    std::vector<int> q(n, 0);
    for (int i = 1; i < n; i++) q[i] = azar_entre(g, minimo, maximo);
    return q;
}

inline long long coste_ruta(const Instancia &p, const Ruta &r) {
    long long total = p(r.back(), r.front());
    for (std::size_t i = 0; i + 1 < r.size(); i++) total += p(r[i], r[i + 1]);
    return total;
}

inline bool ruta_valida(int n, const Ruta &r) {
    if (static_cast<int>(r.size()) != n) return false;
    std::vector<char> visto(n, 0);
    for (int v : r) {
        if (v < 0 || v >= n || visto[v]) return false;
        visto[v] = 1;
    }
    return true;
}

inline void imprimir_ruta(const Ruta &r) {
    for (int v : r) std::cout << v << '-';
    std::cout << r.front() << '\n';
}

// Vecino mas proximo desde 'inicio'
inline Ruta vecino_desde(const Instancia &p, int inicio) {
    int n = p.n(), actual = inicio;
    std::vector<char> visto(n, 0);
    visto[inicio] = 1;
    Ruta ruta{inicio};
    ruta.reserve(n);
    for (int k = 1; k < n; k++) {
        int mejor = -1;
        for (int j = 0; j < n; j++)
            if (!visto[j] && (mejor < 0 || p(actual, j) < p(actual, mejor))) mejor = j;
        visto[mejor] = 1;
        ruta.push_back(actual = mejor);
    }
    return ruta;
}

inline long long ahora_ns() {
    using namespace std::chrono;
    return duration_cast<nanoseconds>(steady_clock::now().time_since_epoch()).count();
}

// Maximo de memoria residente (KiB) segun /proc; -1 si no esta disponible
inline long memoria_pico_kb() {
    std::ifstream f("/proc/self/status");
    std::string palabra;
    long kb = -1;
    while (f >> palabra)
        if (palabra == "VmHWM:") { f >> kb; break; }
    return kb;
}

inline int arg_entero(int argc, char **argv, int pos, int defecto) {
    return argc > pos ? std::stoi(argv[pos]) : defecto;
}
