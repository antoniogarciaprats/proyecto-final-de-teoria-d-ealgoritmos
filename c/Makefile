# Uso: make        compila todos los ejemplos en bin/
#      make clean  borra los ejecutables
CC      = gcc
CFLAGS  = -std=c11 -O2 -Wall -Wextra
LDLIBS  = -lm -pthread
EJ      = $(patsubst %.c,bin/%,$(filter-out ej19_proyecto.c,$(wildcard ej*.c)))
NUCLEO  = $(wildcard ej0[2-9]_*.c) comun.c

all: $(EJ) bin/ej19_proyecto

bin/ej19_proyecto: ej19_proyecto.c $(NUCLEO) algoritmos.h comun.h | bin
	$(CC) $(CFLAGS) -DSIN_MAIN -o $@ ej19_proyecto.c $(NUCLEO) $(LDLIBS)

bin/%: %.c comun.c comun.h | bin
	$(CC) $(CFLAGS) -o $@ $< comun.c $(LDLIBS)

bin:
	mkdir -p bin

clean:
	rm -rf bin
.PHONY: all clean
