"""Lanza la bateria de medidas y guarda datos/resultados.csv y datos/calidad.csv.

Uso: python3 herramientas/benchmark.py [limite_en_segundos] [algoritmo,algoritmo...]
Con la lista de algoritmos solo se repiten esos; los demas datos se conservan.
Cada medida se toma en un proceso nuevo; asi el pico de memoria no se contamina.
"""
import csv
import subprocess
import sys

from lenguajes import CARPETA, ENTORNO, LENGUAJES, RAIZ, orden

LIMITE = float(sys.argv[1]) if len(sys.argv) > 1 else 6.0   # corta la serie al superarlo
ELEGIDOS = sys.argv[2].split(",") if len(sys.argv) > 2 else None
EXACTOS = {"fb": range(6, 14), "bt": range(8, 25, 2), "pd": range(8, 25),
           "rp": (8, 12, 16, 20, 30, 40, 50)}
VORACES = dict.fromkeys(("vp", "il", "2opt", "mst"), (50, 100, 200, 400, 800, 1600, 3200))
SEMILLAS = {"bt": range(1, 6), "rp": range(1, 6), "2opt": range(1, 4)}  # dependen del dato
CABECERA = ["lenguaje", "algoritmo", "n", "semilla", "coste", "mediana_ns", "minimo_ns",
            "pico_kb"]


def medir(lenguaje, algoritmo, n, semilla, reps, calentar):
    r = subprocess.run([*orden(lenguaje, 19), algoritmo, str(n), str(semilla), str(reps),
                        str(calentar)], text=True, capture_output=True, env=ENTORNO,
                       cwd=RAIZ / CARPETA[lenguaje], timeout=300)
    if r.returncode != 0:
        raise RuntimeError(f"{lenguaje} {algoritmo} n={n}: {r.stderr.strip()[-200:]}")
    return r.stdout.strip().split(",")


def main():
    costes, filas = {}, []
    if ELEGIDOS:                                        # conserva las demas series
        with open(RAIZ / "datos" / "resultados.csv", newline="", encoding="ascii") as f:
            filas = [x for x in csv.reader(f) if x[1] not in (*ELEGIDOS, "algoritmo")]
    salida = open(RAIZ / "datos" / "resultados.csv", "w", newline="", encoding="ascii")
    resultados = csv.writer(salida)
    resultados.writerows([CABECERA, *filas])
    for algoritmo, tallas in {**EXACTOS, **VORACES}.items():
        if ELEGIDOS and algoritmo not in ELEGIDOS:
            continue
        for lenguaje in LENGUAJES:
            for n in tallas:
                peor = 0.0
                for semilla in SEMILLAS.get(algoritmo, (7,)):
                    # Sondeo sin calentamiento: decide cuantas repeticiones caben
                    fila = medir(lenguaje, algoritmo, n, semilla, 1, 0)
                    sondeo = int(fila[5]) / 1e9
                    if sondeo < 2:                      # si tarda mas, vale el sondeo
                        reps, calentar = (5, 300) if sondeo < 0.5 else (3, 0)
                        fila = medir(lenguaje, algoritmo, n, semilla, reps, calentar)
                    filas.append(fila)
                    resultados.writerow(fila)
                    salida.flush()                      # no se pierde nada si se corta
                    peor = max(peor, int(fila[5]) / 1e9)
                    if costes.setdefault((algoritmo, n, semilla), fila[4]) != fila[4]:
                        raise RuntimeError(f"Costes distintos entre lenguajes: {fila}")
                print(f"{algoritmo:4s} {lenguaje:6s} n={n:4d}  peor mediana {peor:9.5f} s",
                      flush=True)
                if peor > LIMITE:
                    break
    salida.close()

    # Calidad de las heuristicas frente al optimo: el coste no depende del lenguaje
    with open(RAIZ / "datos" / "calidad.csv", "w", newline="", encoding="ascii") as f:
        w = csv.writer(f)
        w.writerow(["n", "semilla", "optimo", "vp", "il", "2opt", "mst"])
        for n in range(8, 19, 2):
            for semilla in range(1, 51):
                w.writerow([n, semilla, *(medir("C", a, n, semilla, 1, 0)[4]
                                          for a in ("pd", "vp", "il", "2opt", "mst"))])

    # Series sueltas para el ejemplo 18 (columnas n, ms)
    for algoritmo, lenguaje in (("pd", "C"), ("vp", "Python"), ("fb", "Java")):
        nombre = f"ajuste_{algoritmo}_{lenguaje.lower()}.csv"
        with open(RAIZ / "datos" / nombre, "w", newline="", encoding="ascii") as f:
            w = csv.writer(f)
            w.writerow(["n", "ms"])
            for fila in filas:
                if fila[0] == lenguaje and fila[1] == algoritmo:
                    w.writerow([fila[2], f"{int(fila[5]) / 1e6:.6f}"])


if __name__ == "__main__":
    main()
