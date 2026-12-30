// Ejemplo 19. Proyecto integrador: un ejecutable, ocho algoritmos, salida CSV
// Uso: ej19_proyecto <algoritmo> <n> <semilla> <repeticiones> <calentamiento_ms>
#include "algoritmos.hpp"
#include <algorithm>
#include <cstdio>
#include <map>

int main(int argc, char **argv) {
    const std::map<std::string, Ruta (*)(const Instancia &)> tabla = {
        {"fb", fuerza_bruta},     {"bt", backtracking},     {"pd", held_karp},
        {"rp", ramificacion_poda}, {"vp", vecino_proximo},  {"il", insercion_lejana},
        {"2opt", dos_opt},        {"mst", aproximacion_mst}};
    const std::string clave = argc > 1 ? argv[1] : "pd";
    const int n = arg_entero(argc, argv, 2, 12), semilla = arg_entero(argc, argv, 3, 7);
    const int reps = arg_entero(argc, argv, 4, 5);
    const long long calentar = arg_entero(argc, argv, 5, 200) * 1'000'000LL;
    const auto it = tabla.find(clave);
    if (it == tabla.end() || n < 4 || reps < 1) {
        std::cerr << "Uso: " << argv[0]
                  << " fb|bt|pd|rp|vp|il|2opt|mst n>=4 semilla reps ms\n";
        return 1;
    }

    const Instancia p(n, semilla);
    Ruta ruta;
    const long long inicio = ahora_ns();
    while (ahora_ns() - inicio < calentar) ruta = it->second(p);
    std::vector<long long> t(reps);
    for (long long &x : t) {
        long long t0 = ahora_ns();
        ruta = it->second(p);
        x = ahora_ns() - t0;
    }
    if (!ruta_valida(n, ruta)) { std::cerr << "Solucion incoherente\n"; return 1; }
    std::sort(t.begin(), t.end());
    std::cout << "C++," << clave << ',' << n << ',' << semilla << ',' << coste_ruta(p, ruta)
              << ',' << t[reps / 2] << ',' << t[0] << ',' << memoria_pico_kb() << '\n';
}
