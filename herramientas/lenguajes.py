"""Ordenes de ejecucion de cada lenguaje, compartidas por las herramientas."""
import os
import sys
from pathlib import Path

RAIZ = Path(__file__).resolve().parent.parent
EXE = ".exe" if os.name == "nt" else ""

# Entorno minimo: variables como MALLOC_*, JAVA_TOOL_OPTIONS o PYTHON* alteran las medidas
ENTORNO = {k: v for k, v in os.environ.items()
           if k in ("PATH", "SYSTEMROOT", "TEMP", "TMP", "HOME")}


def _unico(carpeta, patron):
    return next((RAIZ / carpeta).glob(patron))


def orden(lenguaje, numero):
    """Orden que ejecuta el ejemplo 'numero' en el lenguaje indicado."""
    if lenguaje == "C":
        return [str(RAIZ / "c" / "bin" / _unico("c", f"ej{numero:02d}_*.c").stem) + EXE]
    if lenguaje == "C++":
        return [str(RAIZ / "cpp" / "bin" / _unico("cpp", f"ej{numero:02d}_*.cpp").stem) + EXE]
    if lenguaje == "Java":
        clase = _unico("java", f"Ej{numero:02d}*.java").stem
        return ["java", "-cp", str(RAIZ / "java" / "clases"), clase]
    return [sys.executable, str(_unico("python", f"ej{numero:02d}_*.py"))]


LENGUAJES = ("C", "C++", "Java", "Python")
CARPETA = {"C": "c", "C++": "cpp", "Java": "java", "Python": "python"}
