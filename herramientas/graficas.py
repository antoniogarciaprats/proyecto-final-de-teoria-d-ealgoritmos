"""Dibuja las graficas del informe a partir de datos/resultados.csv y calidad.csv.

Uso: python3 herramientas/graficas.py      (requiere matplotlib)
Las figuras se guardan en graficas/ en formato SVG y PNG.
"""
import csv
import math
import statistics
from collections import defaultdict

import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
from matplotlib.ticker import FixedLocator, FuncFormatter, NullLocator

from lenguajes import LENGUAJES, RAIZ

DESTINO = RAIZ / "graficas"
TINTA, SUAVE, REJILLA = "#191919", "#666666", "#e3e3e3"
ESTILO = {"C": ("#257de0", "o", "-"), "C++": ("#f47230", "s", "--"),
          "Java": ("#00b894", "^", "-"), "Python": ("#f2a600", "D", "-")}
ALGORITMO = {"fb": "Fuerza bruta", "bt": "Vuelta atrás", "pd": "Prog. dinámica",
             "rp": "Ramificación y poda", "vp": "Vecino más próximo",
             "il": "Inserción del más lejano", "2opt": "2-opt", "mst": "Árbol mínimo"}
COLOR_ALG = {"fb": ("#257de0", "o"), "bt": ("#f47230", "s"),
             "pd": ("#00b894", "^"), "rp": ("#f2a600", "D")}
TEORIA = {
    "fb": ("n!", lambda n: math.factorial(n)),
    "pd": ("n² 2ⁿ", lambda n: n * n * 2.0 ** n),
    "vp": ("n²", lambda n: n * n), "il": ("n²", lambda n: n * n),
    "mst": ("n²", lambda n: n * n), "2opt": ("n²", lambda n: n * n),
}

plt.rcParams.update({
    "font.family": ["Liberation Sans", "DejaVu Sans"], "font.size": 9.5,
    "text.color": TINTA, "axes.labelcolor": SUAVE, "axes.edgecolor": "#bdbdbd",
    "xtick.color": SUAVE, "ytick.color": SUAVE, "axes.spines.top": False,
    "axes.spines.right": False, "axes.grid": True, "grid.color": REJILLA,
    "grid.linewidth": 0.7, "axes.axisbelow": True, "axes.titlesize": 11,
    "axes.titleweight": "bold", "axes.titlelocation": "left", "legend.frameon": False,
    "svg.fonttype": "path", "savefig.bbox": "tight",
})


def leer():
    """series[algoritmo][lenguaje] = [(n, mediana en s, pico KiB, [tiempos])]"""
    crudo = defaultdict(list)
    with open(RAIZ / "datos" / "resultados.csv", newline="", encoding="ascii") as f:
        for r in csv.DictReader(f):
            crudo[r["algoritmo"], r["lenguaje"], int(r["n"])].append(
                (int(r["mediana_ns"]) / 1e9, int(r["pico_kb"])))
    series = defaultdict(lambda: defaultdict(list))
    for (alg, len_, n), v in sorted(crudo.items(), key=lambda x: x[0][2]):
        t = [a for a, _ in v]
        series[alg][len_].append((n, statistics.median(t),
                                  statistics.median(b for _, b in v), t))
    return series


def texto_tiempo(s, _=None):
    for limite, factor, unidad in ((1, 1, "s"), (1e-3, 1e3, "ms"), (1e-6, 1e6, "µs")):
        if s >= limite * 0.999:
            return f"{s * factor:g} {unidad}"
    return f"{s * 1e9:g} ns"


def eje_tiempo(ax):
    ax.set_yscale("log")
    ax.yaxis.set_major_formatter(FuncFormatter(texto_tiempo))
    ax.yaxis.set_minor_locator(NullLocator())


def eje_n_log(ax, valores):
    ax.set_xscale("log")
    ax.xaxis.set_major_locator(FixedLocator(valores))
    ax.xaxis.set_minor_locator(NullLocator())
    ax.xaxis.set_major_formatter(FuncFormatter(lambda v, _: f"{v:g}"))


def guardar(fig, nombre):
    DESTINO.mkdir(exist_ok=True)
    for ext in ("svg", "png"):
        fig.savefig(DESTINO / f"{nombre}.{ext}", dpi=160)
    plt.close(fig)


def curvas(ax, series, alg, columna=1, teoria=True):
    """Una curva por lenguaje y, si procede, la cota teorica escalada al dato de C."""
    for len_ in LENGUAJES:
        datos = series[alg].get(len_, [])
        if not datos:
            continue
        color, marca, linea = ESTILO[len_]
        ax.plot([d[0] for d in datos], [d[columna] for d in datos], color=color,
                marker=marca, ls=linea, lw=2, ms=6, mec="white", mew=0.8, label=len_)
    if teoria and alg in TEORIA:
        nombre, f = TEORIA[alg]
        datos = series[alg]["C"]
        ultimo = datos[-1]
        c = ultimo[1] / f(ultimo[0])
        xs = [d[0] for d in datos if c * f(d[0]) > datos[0][1] / 20]
        ax.plot(xs, [c * f(x) for x in xs], color=SUAVE, lw=1.1, ls=":",
                label=f"c · {nombre}", zorder=1)


def figura_tiempo(series, alg):
    fig, ax = plt.subplots(figsize=(6.7, 3.9))
    curvas(ax, series, alg)
    eje_tiempo(ax)
    ax.set_xlabel("Número de puntos n")
    ax.set_ylabel("Tiempo (mediana)")
    ax.xaxis.set_major_locator(plt.MaxNLocator(integer=True))
    ax.legend(loc="upper left", ncols=1)
    guardar(fig, f"tiempo_{alg}")


def figura_voraces(series):
    fig, ejes = plt.subplots(2, 2, figsize=(6.9, 5.8), sharex=True, sharey=True)
    for ax, alg in zip(ejes.flat, ("vp", "il", "mst", "2opt")):
        curvas(ax, series, alg)
        eje_tiempo(ax)
        eje_n_log(ax, [50, 100, 200, 400, 800, 1600, 3200])
        ax.set_title(ALGORITMO[alg])
    for ax in ejes[1]:
        ax.set_xlabel("Número de puntos n (escala log.)")
        ax.tick_params(axis="x", labelsize=9)
    for ax in ejes[:, 0]:
        ax.set_ylabel("Tiempo (mediana)")
    asas, nombres = ejes[0, 0].get_legend_handles_labels()
    fig.legend(asas, nombres, loc="upper center", ncols=5, bbox_to_anchor=(0.5, 1.02))
    fig.tight_layout(rect=(0, 0, 1, 0.97))
    guardar(fig, "tiempo_voraces")


def figura_algoritmos(series, len_="C"):
    fig, ax = plt.subplots(figsize=(6.7, 4.0))
    for alg, (color, marca) in COLOR_ALG.items():
        d = series[alg][len_]
        ax.plot([x[0] for x in d], [x[1] for x in d], color=color, marker=marca, lw=2,
                ms=6, mec="white", mew=0.8, label=ALGORITMO[alg])
    eje_tiempo(ax)
    ax.set_xlabel("Número de puntos n")
    ax.set_ylabel("Tiempo (mediana)")
    ax.legend(loc="lower right")
    guardar(fig, "comparativa_exactos")


def figura_memoria(series):
    fig, ax = plt.subplots(figsize=(6.7, 3.9))
    curvas(ax, series, "pd", columna=2, teoria=False)
    ns = range(12, 25)
    ax.plot(ns, [4 * (n - 1) * 2 ** (n - 1) / 1024 for n in ns], color=SUAVE, lw=1.1,
            ls=":", label="4 (n−1) 2ⁿ⁻¹ bytes", zorder=1)
    ax.set_yscale("log")
    ax.yaxis.set_minor_locator(NullLocator())
    ax.yaxis.set_major_locator(FixedLocator([2 ** k for k in range(10, 21, 2)]))
    ax.yaxis.set_major_formatter(FuncFormatter(lambda v, _: f"{v / 1024:g} MiB"))
    ax.set_xlabel("Número de puntos n")
    ax.set_ylabel("Pico de memoria residente")
    ax.legend(loc="lower center", bbox_to_anchor=(0.5, 1.0), ncols=5, columnspacing=1.2)
    guardar(fig, "memoria_pd")


def figura_memoria_rp(series):
    fig, ax = plt.subplots(figsize=(6.7, 3.6))
    curvas(ax, series, "rp", columna=2, teoria=False)
    ax.set_yscale("log")
    ax.yaxis.set_minor_locator(NullLocator())
    ax.yaxis.set_major_locator(FixedLocator([2 ** k for k in range(10, 21, 2)]))
    ax.yaxis.set_major_formatter(FuncFormatter(lambda v, _: f"{v / 1024:g} MiB"))
    ax.set_xlabel("Número de puntos n")
    ax.set_ylabel("Pico de memoria residente")
    ax.legend(loc="lower center", bbox_to_anchor=(0.5, 1.0), ncols=5, columnspacing=1.2)
    guardar(fig, "memoria_rp")


def figura_constante(series):
    """t(n) / f(n): si la cota es correcta, la curva tiende a ser horizontal."""
    fig, ejes = plt.subplots(1, 2, figsize=(6.9, 3.3))
    for ax, alg in zip(ejes, ("fb", "pd")):
        nombre, f = TEORIA[alg]
        for len_ in LENGUAJES:
            color, marca, linea = ESTILO[len_]
            d = [x for x in series[alg][len_] if x[0] >= 8]
            ax.plot([x[0] for x in d], [x[1] * 1e9 / f(x[0]) for x in d], color=color,
                    marker=marca, ls=linea, lw=2, ms=5, mec="white", mew=0.8, label=len_)
        ax.set_yscale("log")
        ax.yaxis.set_major_formatter(FuncFormatter(lambda v, _: f"{v:g}"))
        ax.yaxis.set_minor_locator(NullLocator())
        ax.xaxis.set_major_locator(plt.MaxNLocator(integer=True, nbins=7))
        ax.set_title(f"{ALGORITMO[alg]}: t / ({nombre})")
        ax.set_xlabel("n")
    ejes[0].set_ylabel("Nanosegundos por operación")
    asas, nombres = ejes[0].get_legend_handles_labels()
    fig.legend(asas, nombres, loc="upper center", ncols=4, bbox_to_anchor=(0.5, 1.03))
    fig.tight_layout(rect=(0, 0, 1, 0.95))
    guardar(fig, "constante")


def figura_dispersion(series):
    """Todas las semillas de los dos algoritmos sensibles a los datos."""
    fig, ejes = plt.subplots(1, 2, figsize=(6.9, 3.4), sharey=True)
    for ax, alg in zip(ejes, ("bt", "rp")):
        color, marca = COLOR_ALG[alg]
        d = series[alg]["C"]
        for n, _, _, ts in d:
            ax.plot([n] * len(ts), ts, ls="", marker=marca, ms=6, color=color, alpha=0.55,
                    mec="white", mew=0.6)
        ax.plot([x[0] for x in d], [x[1] for x in d], color=TINTA, lw=1.3, label="Mediana")
        eje_tiempo(ax)
        ax.set_title(ALGORITMO[alg])
        ax.set_xlabel("Número de puntos n")
        ax.xaxis.set_major_locator(plt.MaxNLocator(integer=True, nbins=8))
    ejes[0].set_ylabel("Tiempo en C")
    ejes[0].legend(loc="upper left")
    fig.tight_layout()
    guardar(fig, "dispersion")


def figura_calidad():
    grupos = defaultdict(lambda: defaultdict(list))
    with open(RAIZ / "datos" / "calidad.csv", newline="", encoding="ascii") as f:
        for r in csv.DictReader(f):
            for alg in ("vp", "mst", "il", "2opt"):
                grupos[alg][int(r["n"])].append(
                    100 * (int(r[alg]) / int(r["optimo"]) - 1))
    fig, ax = plt.subplots(figsize=(6.7, 3.8))
    estilo = {"vp": ("#257de0", "o"), "mst": ("#f47230", "s"), "il": ("#00b894", "^"),
              "2opt": ("#f2a600", "D")}
    for alg, (color, marca) in estilo.items():
        ns = sorted(grupos[alg])
        y = [statistics.fmean(grupos[alg][n]) for n in ns]
        ax.plot(ns, y, color=color, marker=marca, lw=2, ms=6, mec="white", mew=0.8,
                label=ALGORITMO[alg])
        baja = {"il": 4, "2opt": -9}.get(alg, -3)       # separa las dos etiquetas
        ax.annotate(ALGORITMO[alg], (ns[-1], y[-1]), xytext=(8, baja),
                    textcoords="offset points", fontsize=9.5, color=TINTA)
    ax.set_xlim(right=22.5)
    ax.set_ylim(bottom=0)
    ax.xaxis.set_major_locator(FixedLocator(range(8, 19, 2)))
    ax.yaxis.set_major_formatter(FuncFormatter(lambda v, _: f"{v:g} %"))
    ax.set_xlabel("Número de puntos n")
    ax.set_ylabel("Exceso medio sobre el óptimo")
    guardar(fig, "calidad")


def main():
    series = leer()
    for alg in ("fb", "bt", "pd", "rp"):
        figura_tiempo(series, alg)
    figura_voraces(series)
    figura_algoritmos(series)
    figura_memoria(series)
    figura_memoria_rp(series)
    figura_constante(series)
    figura_dispersion(series)
    figura_calidad()
    print("Figuras guardadas en", DESTINO)


if __name__ == "__main__":
    main()
