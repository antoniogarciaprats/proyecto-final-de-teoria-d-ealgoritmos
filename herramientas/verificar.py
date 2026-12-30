"""Comprueba que las cuatro versiones de cada ejemplo imprimen lo mismo.

Uso: python3 herramientas/verificar.py
Los ejemplos 14 a 17 miden tiempo o memoria: su salida no es comparable.
"""
import subprocess
import sys

from lenguajes import CARPETA, ENTORNO, LENGUAJES, RAIZ, orden

CASOS = {
    1: [(6, 7), (8, 3)],
    2: [(9, 7), (8, 1), (8, 2)],
    3: [(10, 7), (9, 1), (9, 2)],
    4: [(14, 7), (12, 1), (13, 2)],
    5: [(12, 7), (11, 1), (13, 2), (12, 3), (10, 4)],
    6: [(12, 7), (100, 1), (57, 2)],
    7: [(12, 7), (100, 1), (57, 2)],
    8: [(60, 7), (100, 1), (57, 2)],
    9: [(12, 7), (100, 1), (57, 2)],
    10: [(12, 5), (10, 1), (11, 2), (9, 3)],
    11: [(12, 7), (10, 1), (11, 2), (9, 3), (10, 4), (10, 5)],
    12: [(11, 5, 20), (10, 1, 15), (9, 2, 30)],
    13: [(11, 5, 20), (40, 1, 25), (30, 2, 30)],
    18: [("../datos/ajuste_pd_c.csv",), ("../datos/ajuste_vp_python.csv",),
         ("../datos/ajuste_fb_java.csv",)],
}


def salida(lenguaje, numero, argumentos):
    r = subprocess.run([*orden(lenguaje, numero), *map(str, argumentos)], text=True,
                       capture_output=True, env=ENTORNO, check=True,
                       cwd=RAIZ / CARPETA[lenguaje])
    return [x for x in r.stdout.splitlines() if not x.startswith("Tiempo")]


def main():
    fallos = 0
    for numero, listas in CASOS.items():
        for argumentos in listas:
            textos = {l: salida(l, numero, argumentos) for l in LENGUAJES}
            distintos = [l for l in LENGUAJES if textos[l] != textos["C"]]
            fallos += bool(distintos)
            print(f"Ejemplo {numero:2d} {str(argumentos):34s}",
                  "DISTINTO: " + ", ".join(distintos) if distintos else "identico en los 4")
    print("Casos con diferencias:", fallos)
    sys.exit(1 if fallos else 0)


if __name__ == "__main__":
    main()
