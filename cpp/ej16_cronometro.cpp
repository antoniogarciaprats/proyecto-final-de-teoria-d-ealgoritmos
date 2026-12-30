// Ejemplo 16. Arnes de medicion: calentamiento, repeticiones y estadisticos
#include "comun.hpp"
#include <algorithm>
#include <cstdio>
#include <numeric>

struct Resumen { double minimo, q1, mediana, q3, media, desviacion; };

static volatile long long sumidero;    // impide eliminar calculos "inutiles"

static double cuantil(const std::vector<double> &v, double q) {   // v ordenado
    double pos = q * (v.size() - 1);
    std::size_t i = static_cast<std::size_t>(pos);
    return i + 1 < v.size() ? v[i] + (pos - i) * (v[i + 1] - v[i]) : v[i];
}

// Ejecuta la tarea (descartar + n) veces; tiempos en milisegundos
template <typename Tarea>
Resumen medir(Tarea tarea, int descartar, int n) {
    for (int i = 0; i < descartar; i++) sumidero = sumidero + tarea();
    std::vector<double> v(n);
    for (double &x : v) {
        long long t = ahora_ns();
        sumidero = sumidero + tarea();
        x = (ahora_ns() - t) / 1e6;
    }
    double media = std::accumulate(v.begin(), v.end(), 0.0) / n, cuadrados = 0;
    for (double x : v) cuadrados += (x - media) * (x - media);
    std::sort(v.begin(), v.end());
    return {v.front(), cuantil(v, 0.25), cuantil(v, 0.5), cuantil(v, 0.75), media,
            n > 1 ? std::sqrt(cuadrados / (n - 1)) : 0};
}

int main(int argc, char **argv) {
    int n = arg_entero(argc, argv, 1, 500), reps = arg_entero(argc, argv, 2, 31);
    Instancia p(n, 7);
    std::printf("Vecino mas proximo, n=%d, %d repeticiones (ms)\n", n, reps);
    std::printf("calent.   minimo       q1  mediana       q3    media  desv.tip.\n");
    for (int descartar : {0, 200}) {
        Resumen r = medir([&] { return coste_ruta(p, vecino_desde(p, 0)); }, descartar, reps);
        std::printf("%7d %8.4f %8.4f %8.4f %8.4f %8.4f   %8.4f\n", descartar, r.minimo, r.q1,
                    r.mediana, r.q3, r.media, r.desviacion);
    }
}
