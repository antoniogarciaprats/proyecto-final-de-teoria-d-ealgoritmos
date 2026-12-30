# Uso: make        compila todos los ejemplos en bin/
#      make clean  borra los ejecutables
CXX      = g++
CXXFLAGS = -std=c++17 -O2 -Wall -Wextra
LDLIBS   = -pthread
EJ       = $(patsubst %.cpp,bin/%,$(filter-out ej19_proyecto.cpp,$(wildcard ej*.cpp)))
NUCLEO   = $(wildcard ej0[2-9]_*.cpp)

all: $(EJ) bin/ej19_proyecto

bin/ej19_proyecto: ej19_proyecto.cpp $(NUCLEO) algoritmos.hpp comun.hpp | bin
	$(CXX) $(CXXFLAGS) -DSIN_MAIN -o $@ ej19_proyecto.cpp $(NUCLEO) $(LDLIBS)

bin/%: %.cpp comun.hpp | bin
	$(CXX) $(CXXFLAGS) -o $@ $< $(LDLIBS)

bin:
	mkdir -p bin

clean:
	rm -rf bin
.PHONY: all clean
