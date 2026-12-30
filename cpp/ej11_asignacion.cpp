// Ejemplo 11. Asignacion de conductores a rutas con incompatibilidades
#include "comun.hpp"
#include <algorithm>
#include <bitset>
#include <cstdio>

class Asignacion {
public:
    Asignacion(int n, unsigned semilla) : n_(n), c_(n, std::vector<int>(n)), minimo_(n) {
        std::minstd_rand g(semilla);
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                int c = azar_entre(g, 10, 99);
                bool veto = g() % 5 == 0;
                c_[i][j] = veto && i != j ? INF : c;       // diagonal factible
            }
            minimo_[i] = *std::min_element(c_[i].begin(), c_[i].end());
        }
    }

    // Tecnica 1: vuelta atras
    int vuelta_atras() {
        int resto = 0;
        for (int m : minimo_) resto += m;
        actual_.assign(n_, 0);
        ocupada_.assign(n_, 0);
        mejor_ = INF;
        explorar(0, 0, resto);
        return mejor_;
    }

    // Tecnica 2: T[S] = coste minimo de cubrir S con los |S| primeros conductores
    int dinamica() const {
        const std::size_t total = std::size_t{1} << n_;
        std::vector<int> T(total, INF);
        T[0] = 0;
        for (std::size_t S = 1; S < total; S++) {
            int i = static_cast<int>(std::bitset<64>(S).count()) - 1;
            for (int j = 0; j < n_; j++) {
                if (!(S >> j & 1) || c_[i][j] == INF) continue;
                int previo = T[S ^ (std::size_t{1} << j)];
                if (previo < INF) T[S] = std::min(T[S], previo + c_[i][j]);
            }
        }
        return T[total - 1];
    }

    // Tecnica 3: cada conductor toma la ruta libre y compatible mas barata
    int voraz() const {
        std::vector<char> ocupada(n_, 0);
        int total = 0;
        for (int i = 0; i < n_; i++) {
            int k = -1;
            for (int j = 0; j < n_; j++)
                if (!ocupada[j] && c_[i][j] < INF && (k < 0 || c_[i][j] < c_[i][k])) k = j;
            if (k < 0) return INF;                         // callejon sin salida
            ocupada[k] = 1;
            total += c_[i][k];
        }
        return total;
    }
    long long nodos() const { return nodos_; }
    const std::vector<int> &optima() const { return optima_; }

private:
    void explorar(int i, int acumulado, int resto) {
        nodos_++;
        if (acumulado + resto >= mejor_) return;
        if (i == n_) { mejor_ = acumulado; optima_ = actual_; return; }
        for (int j = 0; j < n_; j++) {
            if (ocupada_[j] || c_[i][j] == INF) continue;
            ocupada_[j] = 1;
            actual_[i] = j;
            explorar(i + 1, acumulado + c_[i][j], resto - minimo_[i]);
            ocupada_[j] = 0;
        }
    }
    int n_, mejor_ = INF;
    std::vector<std::vector<int>> c_;          // INF = pareja vetada
    std::vector<int> minimo_, actual_, optima_;
    std::vector<char> ocupada_;
    long long nodos_ = 0;
};

int main(int argc, char **argv) {
    int n = arg_entero(argc, argv, 1, 12);
    Asignacion a(n, arg_entero(argc, argv, 2, 7));
    long long t = ahora_ns();
    int mejor = a.vuelta_atras();
    std::printf("Vuelta atras:          %d  (nodos %lld)\n", mejor, a.nodos());
    std::printf("Programacion dinamica: %d  (estados %lld)\n", a.dinamica(), 1LL << n);
    int v = a.voraz();
    if (v == INF) std::printf("Voraz:                 sin solucion\n");
    else std::printf("Voraz:                 %d  (%.1f %% peor)\n", v,
                     100.0 * (v - mejor) / mejor);
    std::printf("Asignacion optima:");
    for (int i = 0; i < n; i++) std::printf(" %d->%d", i, a.optima()[i]);
    std::printf("\nTiempo: %.3f ms\n", (ahora_ns() - t) / 1e6);
}
