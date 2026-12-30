/* Ejemplo 17. Memoria prevista y memoria medida para la tabla de Held-Karp */
#include "comun.h"
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char **argv) {
    int maximo = arg_entero(argc, argv, 1, 22);
    long base = memoria_pico_kb();
    printf("Memoria residente inicial: %ld KiB\n", base);
    printf(" n   prevista (KiB)   medida (KiB)   medida/prevista\n");
    for (int n = 14; n <= maximo; n += 2) {
        size_t celdas = (size_t)(n - 1) << (n - 1);
        double prevista = celdas * sizeof(int) / 1024.0;
        int *T = reservar(celdas, sizeof *T);
        for (size_t k = 0; k < celdas; k++) T[k] = (int)k;     /* toca las paginas */
        long medida = memoria_pico_kb() - base;
        printf("%2d   %14.0f   %12ld   %15.2f\n", n, prevista, medida, medida / prevista);
        if (T[celdas - 1] != (int)(celdas - 1)) return 1;
        free(T);
    }
    return 0;
}
