/* Ejemplo 18. Que cota explica las medidas? Ajuste de modelos t = c f(n) */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#define MAXIMO 200
#define MODELOS 7

/* ln f(n) de cada modelo: en logaritmos nunca hay desbordamiento */
static double ln_modelo(int k, double n) {
    double s = 0;
    switch (k) {
        case 0: return log(n);
        case 1: return log(n) + log(log(n));
        case 2: return 2 * log(n);
        case 3: return 3 * log(n);
        case 4: return n * log(2);
        case 5: return 2 * log(n) + n * log(2);
        default:
            for (int i = 2; i <= (int)n; i++) s += log(i);
            return s;
    }
}

int main(int argc, char **argv) {
    static const char *nombre[MODELOS] = { "n", "n log n", "n^2", "n^3", "2^n",
                                           "n^2 2^n", "n!" };
    const char *fichero = argc > 1 ? argv[1] : "../datos/ajuste_pd_c.csv";
    FILE *f = fopen(fichero, "r");
    if (f == NULL) { perror(fichero); return EXIT_FAILURE; }
    double n[MAXIMO], t[MAXIMO];
    char linea[256];
    int m = 0;
    while (m < MAXIMO && fgets(linea, sizeof linea, f))
        if (sscanf(linea, "%lf,%lf", &n[m], &t[m]) == 2) m++;    /* salta cabecera */
    fclose(f);
    if (m < 3) { fprintf(stderr, "Faltan datos en %s\n", fichero); return EXIT_FAILURE; }

    /* Pendiente log-log por minimos cuadrados: exponente aparente */
    double sx = 0, sy = 0, sxx = 0, sxy = 0;
    for (int i = 0; i < m; i++) {
        double x = log(n[i]), y = log(t[i]);
        sx += x; sy += y; sxx += x * x; sxy += x * y;
    }
    printf("Medidas: %d  (n de %.0f a %.0f)\n", m, n[0], n[m - 1]);
    printf("Exponente aparente log-log: %.2f\n", (m * sxy - sx * sy) / (m * sxx - sx * sx));

    int mejor = 0;
    double menor = 1e300;
    printf("modelo      constante c   dispersion\n");
    for (int k = 0; k < MODELOS; k++) {
        double media = 0, var = 0;
        for (int i = 0; i < m; i++) media += (log(t[i]) - ln_modelo(k, n[i])) / m;
        for (int i = 0; i < m; i++) {
            double r = log(t[i]) - ln_modelo(k, n[i]) - media;
            var += r * r / (m - 1);
        }
        printf("%-9s   %11.3e   %10.3f\n", nombre[k], exp(media), sqrt(var));
        if (sqrt(var) < menor) { menor = sqrt(var); mejor = k; }
    }
    printf("Modelo mas compatible: %s\n", nombre[mejor]);
    return 0;
}
