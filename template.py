#!/usr/bin/env python3
import sys
import re
from collections import deque, Counter, defaultdict
from bisect import bisect_left, bisect_right
from math import gcd

# =========================
#  I/O: modos de lectura
# =========================

def read_line():
    """Lee una línea (sin \n). Devuelve '' si EOF."""
    s = sys.stdin.buffer.readline()
    if not s:
        return ""
    return s.decode().rstrip("\n")

def read_all_tokens():
    """
    Lee TODO y separa por whitespace.
    Ultra rápido para inputs grandes de ints.
    Uso:
        data = read_all_tokens()
        it = iter(data)
        n = int(next(it)); ...
    """
    return sys.stdin.buffer.read().split()

def read_all_text():
    """Lee TODO como string (útil para parsing custom con regex)."""
    return sys.stdin.buffer.read().decode()

# =========================
#  Parsing útil para CodeVita
# =========================

def split_csv(line: str):
    """Split por comas (CSV simple). Mantiene strings vacíos si hay ',,'."""
    return line.split(",")

def split_by_delims(line: str, delims=r"[,\s;|:]+"):
    """
    Split por varios separadores (regex).
    Por defecto separa por: espacios, comas, ; | :
    """
    parts = re.split(delims, line.strip())
    return [p for p in parts if p != ""]

def ints_from_line(line: str):
    """Extrae todos los enteros (incluye negativos) de una línea."""
    return list(map(int, re.findall(r"-?\d+", line)))

def floats_from_line(line: str):
    """Extrae floats (incluye negativos y decimales)."""
    # Ej: -12, 3.14, -0.5
    return list(map(float, re.findall(r"-?\d+(?:\.\d+)?", line)))

def until_eof_lines():
    """Devuelve lista de líneas (sin \n) hasta EOF."""
    return sys.stdin.buffer.read().decode().splitlines()

# =========================
#  Utilidades rápidas
# =========================

def powmod(a, e, mod):
    return pow(a, e, mod)

def lcm(a, b):
    return a // gcd(a, b) * b

# =========================
#  Solve
# =========================

def solve():
    """
    Plantilla de estrategia:
    - Si input es gigante y numérico: usa read_all_tokens()
    - Si hay parsing raro por líneas: usa read_line() / until_eof_lines()
    - Si hay separadores mixtos: split_by_delims() o ints_from_line()
    """

    # --- EJEMPLO 1: lectura por tokens (rápido) ---
    # data = read_all_tokens()
    # if not data: return
    # it = iter(data)
    # n = int(next(it))
    # arr = [int(next(it)) for _ in range(n)]
    # print(sum(arr))
    # return

    # --- EJEMPLO 2: lectura por líneas / hasta EOF ---
    # lines = until_eof_lines()
    # for line in lines:
    #     nums = ints_from_line(line)
    #     ...

    # --- EJEMPLO 3: CSV / separadores raros ---
    # line = read_line()
    # parts = split_csv(line)
    # ...

    pass

if __name__ == "__main__":
    solve()
