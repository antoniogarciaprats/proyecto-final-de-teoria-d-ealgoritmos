// algoritmos.hpp - Prototipos del nucleo: todos devuelven una ruta completa
#pragma once
#include "comun.hpp"

Ruta fuerza_bruta(const Instancia &p);
Ruta backtracking(const Instancia &p);
Ruta held_karp(const Instancia &p);
Ruta ramificacion_poda(const Instancia &p);
Ruta vecino_proximo(const Instancia &p);
Ruta insercion_lejana(const Instancia &p);
Ruta dos_opt(const Instancia &p);
Ruta aproximacion_mst(const Instancia &p);
