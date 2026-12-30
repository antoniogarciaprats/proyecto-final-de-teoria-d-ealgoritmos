// Ejemplo 5. Ramificacion y poda: cota por arbol minimo y penalizaciones
#include "algoritmos.hpp"
#include <algorithm>
#include <cstdio>
#include <queue>

struct Nodo {
    int cota, coste;                 // cota inferior y coste acumulado
    long long id;                    // orden de creacion: desempate estable
    std::vector<unsigned char> ruta; // puntos ya fijados
};

struct Peor {                        // priority_queue extrae el "mayor": se invierte
    bool operator()(const Nodo &a, const Nodo &b) const {
        if (a.cota != b.cota) return a.cota > b.cota;
        if (a.ruta.size() != b.ruta.size()) return a.ruta.size() < b.ruta.size();
        return a.id > b.id;
    }
};

struct Estadistica { long long generados = 0; std::size_t vivos = 0; int raiz = 0; };
static Estadistica est;

// Prim sobre los puntos de vs. Si grado != nullptr acumula el grado de cada uno
static int arbol_minimo(const std::vector<int> &w, int n, const std::vector<int> &vs,
                        std::vector<int> *grado = nullptr) {
    const int m = static_cast<int>(vs.size());
    std::vector<int> cerca(m, INF), padre(m, 0);
    std::vector<char> dentro(m, 0);
    cerca[0] = 0;
    int total = 0;
    for (int k = 0; k < m; k++) {
        int u = -1;
        for (int j = 0; j < m; j++)
            if (!dentro[j] && (u < 0 || cerca[j] < cerca[u])) u = j;
        dentro[u] = 1;
        total += cerca[u];
        if (grado && k > 0) { (*grado)[vs[u]]++; (*grado)[vs[padre[u]]]++; }
        for (int j = 0; j < m; j++) {
            int c = w[vs[u] * n + vs[j]];
            if (!dentro[j] && c < cerca[j]) { cerca[j] = c; padre[j] = u; }
        }
    }
    return total;
}

// Ascenso de subgradiente sobre 1-arboles (Held y Karp). Escribe en w los pesos
// d(i,j) + pi_i + pi_j y devuelve 2 * suma(pi), lo que se encarece toda ruta.
static int penalizar(const Instancia &p, int superior, int iteraciones,
                     std::vector<int> &w) {
    const int n = p.n();
    std::vector<int> pi(n, 0), mejor_pi(n, 0), vs;
    for (int i = 1; i < n; i++) vs.push_back(i);
    auto pesar = [&](const std::vector<int> &q) {
        int suma = 0;
        for (int i = 0; i < n; i++) {
            suma += 2 * q[i];
            for (int j = 0; j < n; j++) w[i * n + j] = i == j ? 0 : p(i, j) + q[i] + q[j];
        }
        return suma;
    };
    double lambda = 1.0;
    int sin_mejora = 0, mejor = -INF;
    for (int it = 0; it <= iteraciones; it++) {
        int suma = pesar(pi);
        std::vector<int> grado(n, 0);
        int total = arbol_minimo(w, n, vs, &grado) - suma;
        int a = -1, b = -1;                       // dos aristas mas baratas de 0
        for (int j = 1; j < n; j++) {
            if (a < 0 || w[j] < w[a]) { b = a; a = j; }
            else if (b < 0 || w[j] < w[b]) b = j;
        }
        total += w[a] + w[b];
        grado[0] = 2; grado[a]++; grado[b]++;
        if (total > mejor) {
            mejor = total;
            sin_mejora = 0;
            mejor_pi = pi;
        } else if (++sin_mejora == 10) { lambda /= 2; sin_mejora = 0; }
        int norma = 0;
        for (int g : grado) norma += (g - 2) * (g - 2);
        if (norma == 0) break;                    // el 1-arbol ya es una ruta
        double paso = lambda * (1.02 * superior - total) / norma;
        for (int i = 0; i < n; i++)
            pi[i] += static_cast<int>(std::floor(paso * (grado[i] - 2) + 0.5));
    }
    est.raiz = mejor;
    return pesar(mejor_pi);
}

static Ruta resolver(const Instancia &p, int iteraciones) {
    const int n = p.n();
    Ruta ruta = vecino_desde(p, 0);                   // primera solucion factible
    std::vector<int> w(n * n);
    const int superior = static_cast<int>(coste_ruta(p, ruta));
    const int extra = penalizar(p, superior, iteraciones, w);
    int mejor = superior + extra;                     // coste en la escala de w
    std::priority_queue<Nodo, std::vector<Nodo>, Peor> q;
    q.push({est.raiz + extra, 0, 0, {0}});            // ningun hijo rebaja la cota
    est.generados = 1;
    est.vivos = 1;

    while (!q.empty()) {
        Nodo x = q.top();
        q.pop();
        if (x.cota >= mejor) break;                   // ningun vivo puede mejorar
        std::vector<char> visto(n, 0);
        for (int v : x.ruta) visto[v] = 1;
        int actual = x.ruta.back();
        for (int j = 1; j < n; j++) {
            if (visto[j]) continue;
            est.generados++;
            int coste = x.coste + w[actual * n + j];
            if (static_cast<int>(x.ruta.size()) == n - 1) {   // hoja: cerrar
                if (coste + w[j * n] < mejor) {
                    mejor = coste + w[j * n];
                    ruta.assign(x.ruta.begin(), x.ruta.end());
                    ruta.push_back(j);
                }
                continue;
            }
            std::vector<int> vs{j};                   // j y los pendientes
            int vuelta = INF;                         // arista de regreso minima
            for (int k = 1; k < n; k++)
                if (!visto[k] && k != j) {
                    vs.push_back(k);
                    vuelta = std::min(vuelta, w[k * n]);
                }
            int cota = std::max(x.cota, coste + arbol_minimo(w, n, vs) + vuelta);
            if (cota >= mejor) continue;              // poda
            Nodo h{cota, coste, est.generados, x.ruta};
            h.ruta.push_back(static_cast<unsigned char>(j));
            q.push(std::move(h));
        }
        est.vivos = std::max(est.vivos, q.size());
    }
    return ruta;
}

Ruta ramificacion_poda(const Instancia &p) { return resolver(p, 100); }

#ifndef SIN_MAIN
int main(int argc, char **argv) {
    Instancia p(arg_entero(argc, argv, 1, 12), arg_entero(argc, argv, 2, 7));
    long long t = ahora_ns();
    Ruta ruta;
    for (int it : {0, 100}) {
        ruta = resolver(p, it);
        std::printf("Iteraciones %3d: coste %lld, cota raiz %d, generados %lld, vivos %zu\n",
                    it, coste_ruta(p, ruta), est.raiz, est.generados, est.vivos);
    }
    std::printf("Ruta: ");
    imprimir_ruta(ruta);
    std::printf("Tiempo: %.3f ms\n", (ahora_ns() - t) / 1e6);
}
#endif
