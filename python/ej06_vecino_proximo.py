"""Ejemplo 6. Heuristica voraz del vecino mas proximo con arranque multiple."""
import time

from comun import Instancia, arg, coste_ruta, texto_ruta, vecino_desde


def vecino_proximo(p):
    return vecino_desde(p, 0)


def girar(ruta):
    """Gira el ciclo para que comience en el deposito (no altera su coste)."""
    k = ruta.index(0)
    return ruta[k:] + ruta[:k]


def main():
    n = arg(1, 12)
    p = Instancia(n, arg(2, 7))
    t = time.perf_counter_ns()
    print("Desde el deposito:", coste_ruta(p, vecino_proximo(p)))
    rutas = [vecino_desde(p, s) for s in range(n)]
    costes = [coste_ruta(p, r) for r in rutas]
    origen = min(range(n), key=costes.__getitem__)
    print(f"Arranque multiple: mejor {costes[origen]} (origen {origen}), "
          f"peor {max(costes)}, media {sum(costes) / n:.1f}")
    print("Ruta:", texto_ruta(girar(rutas[origen])))
    print(f"Tiempo: {(time.perf_counter_ns() - t) / 1e6:.3f} ms")


if __name__ == "__main__":
    main()
