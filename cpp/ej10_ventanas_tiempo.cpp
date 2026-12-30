// Ejemplo 10. Ruta con ventanas de tiempo: programacion dinamica (S, j)
#include "comun.hpp"
#include <algorithm>
#include <cstdio>

constexpr int SERVICIO = 10;              // minutos de descarga en cada cliente
struct Ventana { int abre, cierra; };

// Ventanas alrededor de una ruta de referencia, para garantizar factibilidad
static std::vector<Ventana> crear_ventanas(const Instancia &p, unsigned semilla) {
    Ruta ref = vecino_desde(p, 0);
    std::minstd_rand g(semilla + 2000);
    std::vector<Ventana> v(p.n(), {0, INF});
    int t = 0;
    for (int k = 1; k < p.n(); k++) {
        t += p(ref[k - 1], ref[k]);
        int abre = std::max(0, t - azar_entre(g, 0, 80));
        int cierra = t + azar_entre(g, 50, 600);
        v[ref[k]] = {abre, cierra};
        t += SERVICIO;
    }
    return v;
}

int main(int argc, char **argv) {
    int n = arg_entero(argc, argv, 1, 12), semilla = arg_entero(argc, argv, 2, 5);
    Instancia p(n, semilla);
    const int m = n - 1;
    auto v = crear_ventanas(p, semilla);
    long long reloj = ahora_ns();

    // T(S,j): instante mas temprano de INICIO de servicio en j+1 tras servir S
    const std::size_t total = std::size_t{1} << m;
    std::vector<int> tabla(total * m, INF);
    auto T = [&](std::size_t S, int j) -> int & { return tabla[S * m + j]; };
    long long factibles = 0;
    for (std::size_t S = 1; S < total; S++)
        for (int j = 0; j < m; j++) {
            if (!(S >> j & 1)) continue;
            std::size_t R = S ^ (std::size_t{1} << j);
            int llegada = R ? INF : p(0, j + 1);
            for (int k = 0; k < m; k++)
                if ((R >> k & 1) && T(R, k) < INF)
                    llegada = std::min(llegada, T(R, k) + SERVICIO + p(k + 1, j + 1));
            if (llegada > v[j + 1].cierra) continue;       // fuera de ventana
            T(S, j) = std::max(llegada, v[j + 1].abre);    // espera si es pronto
            factibles++;
        }

    int fin = INF, ultimo = 0;
    for (int j = 0; j < m; j++) {
        int t = T(total - 1, j);
        if (t < INF && t + SERVICIO + p(j + 1, 0) < fin) {
            fin = t + SERVICIO + p(j + 1, 0);
            ultimo = j;
        }
    }
    std::printf("Estados factibles: %lld de %lld\n", factibles,
                static_cast<long long>(m) << (m - 1));
    if (fin == INF) {
        std::printf("No existe ninguna ruta que respete las ventanas\n");
    } else {
        Ruta ruta(n, 0);
        std::size_t S = total - 1;
        for (int pos = m; pos >= 1; pos--) {               // marcha atras
            ruta[pos] = ultimo + 1;
            std::size_t R = S ^ (std::size_t{1} << ultimo);
            int siguiente = -1, mejor = INF;
            for (int k = 0; k < m; k++)
                if ((R >> k & 1) && T(R, k) < INF) {
                    int t = T(R, k) + SERVICIO + p(k + 1, ultimo + 1);
                    if (t < mejor) { mejor = t; siguiente = k; }
                }
            S = R;
            ultimo = siguiente;
        }
        std::printf("Regreso al deposito: %d\nRuta: ", fin);
        imprimir_ruta(ruta);
        std::printf("cliente  ventana        llega  espera  inicia\n");
        int t = -SERVICIO;
        for (int k = 1; k < n; k++) {
            int j = ruta[k], llega = t + SERVICIO + p(ruta[k - 1], j);
            t = std::max(llega, v[j].abre);
            std::printf("%7d  [%4d, %4d]  %5d  %6d  %6d\n", j, v[j].abre, v[j].cierra,
                        llega, t - llega, t);
        }
    }
    std::printf("Tiempo: %.3f ms\n", (ahora_ns() - reloj) / 1e6);
}
