// Ejemplo 18. Que cota explica las medidas? Ajuste de modelos t = c f(n)
#include <cmath>
#include <cstdio>
#include <fstream>
#include <functional>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

struct Modelo { const char *nombre; std::function<double(double)> ln; };

int main(int argc, char **argv) {
    const std::vector<Modelo> modelos = {        // ln f(n): sin desbordamiento
        {"n",       [](double n) { return std::log(n); }},
        {"n log n", [](double n) { return std::log(n) + std::log(std::log(n)); }},
        {"n^2",     [](double n) { return 2 * std::log(n); }},
        {"n^3",     [](double n) { return 3 * std::log(n); }},
        {"2^n",     [](double n) { return n * std::log(2.0); }},
        {"n^2 2^n", [](double n) { return 2 * std::log(n) + n * std::log(2.0); }},
        {"n!",      [](double n) { return std::lgamma(n + 1); }},
    };
    const std::string fichero = argc > 1 ? argv[1] : "../datos/ajuste_pd_c.csv";
    std::ifstream f(fichero);
    if (!f) { std::cerr << "No se puede abrir " << fichero << '\n'; return 1; }
    std::vector<double> n, t;
    for (std::string linea; std::getline(f, linea);) {
        std::istringstream s(linea);
        double a, b;
        char coma;
        if (s >> a >> coma >> b) { n.push_back(a); t.push_back(b); }   // salta cabecera
    }
    const std::size_t m = n.size();
    if (m < 3) { std::cerr << "Faltan datos en " << fichero << '\n'; return 1; }

    // Pendiente log-log por minimos cuadrados: exponente aparente
    double sx = 0, sy = 0, sxx = 0, sxy = 0;
    for (std::size_t i = 0; i < m; i++) {
        double x = std::log(n[i]), y = std::log(t[i]);
        sx += x; sy += y; sxx += x * x; sxy += x * y;
    }
    std::printf("Medidas: %zu  (n de %.0f a %.0f)\n", m, n.front(), n.back());
    std::printf("Exponente aparente log-log: %.2f\n",
                (m * sxy - sx * sy) / (m * sxx - sx * sx));

    const Modelo *mejor = nullptr;
    double menor = 1e300;
    std::printf("modelo      constante c   dispersion\n");
    for (const Modelo &mo : modelos) {
        double media = 0, var = 0;
        for (std::size_t i = 0; i < m; i++) media += (std::log(t[i]) - mo.ln(n[i])) / m;
        for (std::size_t i = 0; i < m; i++) {
            double r = std::log(t[i]) - mo.ln(n[i]) - media;
            var += r * r / (m - 1);
        }
        std::printf("%-9s   %11.3e   %10.3f\n", mo.nombre, std::exp(media), std::sqrt(var));
        if (std::sqrt(var) < menor) { menor = std::sqrt(var); mejor = &mo; }
    }
    std::printf("Modelo mas compatible: %s\n", mejor->nombre);
}
