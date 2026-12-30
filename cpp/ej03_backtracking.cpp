// Ejemplo 3. Vuelta atras con tres niveles de poda
#include "algoritmos.hpp"
#include <algorithm>
#include <cstdio>
#include <utility>

enum class Poda { ninguna, coste_parcial, cota_inferior };

class Busqueda {
public:
    Busqueda(const Instancia &p, Poda poda)
        : p_(p), poda_(poda), orden_(p.n()), minimo_(p.n()), visto_(p.n(), 0) {
        int n = p.n();
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) if (j != i) orden_[i].push_back(j);
            std::stable_sort(orden_[i].begin(), orden_[i].end(),
                             [&](int a, int b) { return p(i, a) < p(i, b); });
            minimo_[i] = p(i, orden_[i].front());
        }
    }
    Ruta resolver() {
        parcial_ = {0};
        visto_[0] = 1;
        long long resto = 0;
        for (int m : minimo_) resto += m;
        explorar(0, resto);
        return mejor_ruta_;
    }
    long long coste() const { return mejor_; }
    long long nodos() const { return nodos_; }

private:
    void explorar(long long coste, long long resto) {
        int n = p_.n(), actual = parcial_.back();
        nodos_++;
        if (static_cast<int>(parcial_.size()) == n) {      // ruta completa: cerrar
            long long total = coste + p_(actual, 0);
            if (total < mejor_) { mejor_ = total; mejor_ruta_ = parcial_; }
            return;
        }
        if (poda_ == Poda::coste_parcial && coste >= mejor_) return;
        if (poda_ == Poda::cota_inferior && coste + resto >= mejor_) return;
        for (int j : orden_[actual]) {
            if (visto_[j]) continue;
            visto_[j] = 1;                                 // decidir
            parcial_.push_back(j);
            explorar(coste + p_(actual, j), resto - minimo_[actual]);
            parcial_.pop_back();                           // deshacer
            visto_[j] = 0;
        }
    }
    const Instancia &p_;
    Poda poda_;
    std::vector<std::vector<int>> orden_;   // vecinos de cada punto, por cercania
    std::vector<int> minimo_;               // arista mas barata que toca cada punto
    std::vector<char> visto_;
    Ruta parcial_, mejor_ruta_;
    long long mejor_ = INF, nodos_ = 0;
};

Ruta backtracking(const Instancia &p) {
    return Busqueda(p, Poda::cota_inferior).resolver();
}

#ifndef SIN_MAIN
int main(int argc, char **argv) {
    Instancia p(arg_entero(argc, argv, 1, 10), arg_entero(argc, argv, 2, 7));
    const std::pair<Poda, const char *> modos[] = {
        {Poda::ninguna, "sin poda"},
        {Poda::coste_parcial, "coste parcial"},
        {Poda::cota_inferior, "cota inferior"}};
    long long t = ahora_ns();
    Ruta ruta;
    for (auto [poda, nombre] : modos) {
        Busqueda b(p, poda);
        ruta = b.resolver();
        std::printf("%-14s coste %lld  nodos %lld\n", nombre, b.coste(), b.nodos());
    }
    std::printf("Ruta: ");
    imprimir_ruta(ruta);
    std::printf("Tiempo: %.3f ms\n", (ahora_ns() - t) / 1e6);
}
#endif
