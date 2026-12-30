/* algoritmos.h - Prototipos del nucleo: todos resuelven el mismo problema.
   Reciben la instancia, escriben en 'ruta' las n visitas y devuelven el coste. */
#ifndef ALGORITMOS_H
#define ALGORITMOS_H
#include "comun.h"

long long fuerza_bruta(const Instancia *p, int *ruta);
long long backtracking(const Instancia *p, int *ruta);
long long held_karp(const Instancia *p, int *ruta);
long long ramificacion_poda(const Instancia *p, int *ruta);
long long vecino_proximo(const Instancia *p, int *ruta);
long long insercion_lejana(const Instancia *p, int *ruta);
long long dos_opt(const Instancia *p, int *ruta);
long long aproximacion_mst(const Instancia *p, int *ruta);

#endif
