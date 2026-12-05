#!/usr/bin/env python3
"""Re-run the checks behind the table of cyclic covers.

  python3 code/gc_table.py covers           verify the words for n <= 9 in refs/covers.json with gc_verify.py
  python3 code/gc_table.py odd              n = 11 and 13: count the uncovered permutations of the stored words
                                            with code/gc.c, over all n! permutations (about 7 minutes)
  python3 code/gc_table.py n15              n = 15: count the uncovered permutations of two words of length 112 with
                                            code/gc.c, over the permutations that begin with 1 (about 90 minutes,
                                            two processes)
  python3 code/gc_table.py n17              the family word of length 144 for n = 17 misses one permutation
  python3 code/gc_table.py exact            m(2), ..., m(6): no cover one letter shorter (exhaustive, about
                                            12 minutes of processor time, in four processes), and the stored word is a cover

`exact` compiles code/gc.c and runs `gc exhaust n m-1`. That search goes through every word of length m-1 in
which all n letters occur and whose letters first occur in the order 1, 2, ..., n; their number must equal the
Stirling number of the second kind S(m-1, n), which is checked. A cover of length m-1 would stay a cover after
renaming its letters, and a cover must contain every letter, so no cover of length m-1 exists; inserting a
letter into a cover gives a cover, so none shorter exists either.
"""
import json
import os
import subprocess
import sys
from functools import lru_cache

import gc_verify

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
with open(os.path.join(ROOT, "refs", "covers.json")) as f:
    COVERS = {int(n): w for n, w in json.load(f).items()}


@lru_cache(None)
def stirling2(n, k):
    if n == k:
        return 1
    if k == 0 or k > n:
        return 0
    return k * stirling2(n - 1, k) + stirling2(n - 1, k - 1)


def covers():
    lengths = []
    for n in sorted(COVERS):
        if n > 9:
            continue
        w = COVERS[n]
        missing = gc_verify.uncovered(n, w)
        if missing:
            sys.exit(f"n = {n}: the stored word leaves {len(missing)} permutations uncovered")
        lengths.append(f"n = {n}: {len(w)}")
    print("RESULT: covers verified, lengths " + ", ".join(lengths))


def build():
    exe = os.path.join(ROOT, "tmp", "gc")
    os.makedirs(os.path.dirname(exe), exist_ok=True)
    subprocess.run(["gcc", "-O2", "-o", exe, os.path.join(HERE, "gc.c"), "-lm"], check=True)
    return exe


def odd():
    exe = build()
    env = {k: v for k, v in os.environ.items() if not k.startswith("GC_")}   # no shortcut: all n! permutations
    for n in (11, 13):
        w = COVERS[n]
        if len(w) != (n * n - 1) // 2:
            sys.exit(f"n = {n}: the stored word has length {len(w)}")
        out = subprocess.run([exe, "count", str(n)] + [str(x) for x in w], capture_output=True, text=True, check=True, env=env).stdout
        if f"length {len(w)}, uncovered permutations: 0 of" not in out:
            sys.exit(f"n = {n}: {out.strip()}")
    print("RESULT: covers of length 60 for n = 11 and of length 84 for n = 13")


def run(a, b):
    return list(range(a, b + 1)) if a <= b else list(range(a, b - 1, -1))


def n15():
    """Two words of length 112 for n = 15. Only the permutations that begin with 1 are counted (GC_FIRST): a
    cyclic word covers a permutation if and only if it covers each of its cyclic shifts, and every permutation
    has exactly one cyclic shift that begins with 1."""
    exe = build()
    n = 15
    words = {
        "(1..15)^3 (1..8) (15..1)^3 (15..2)": run(1, 15) * 3 + run(1, 8) + run(15, 1) * 3 + run(15, 2),
        "(5..15) (1..15)^3 (14..1) (15..1)^2 (15..4)": run(5, 15) + run(1, 15) * 3 + run(14, 1) + run(15, 1) * 2 + run(15, 4),
    }
    env = dict(os.environ, GC_FIRST="1")
    jobs = []
    for name, w in words.items():
        if len(w) != 112:
            sys.exit(f"{name}: length {len(w)}")
        jobs.append((name, subprocess.Popen([exe, "count", str(n)] + [str(x) for x in w], stdout=subprocess.PIPE, text=True, env=env)))
    for name, job in jobs:
        out = job.communicate()[0]
        if job.returncode != 0 or "length 112, uncovered permutations: 0 of 1307674368000" not in out:
            sys.exit(f"{name}: {out.strip()}")
    print("RESULT: two covers of length 112 for n = 15")


def n17():
    n = 17
    w = list(range(1, 18)) * 4 + list(range(1, 10)) + list(range(17, 0, -1)) * 3 + list(range(17, 1, -1))
    p = [3, 7, 4, 2, 12, 16, 17, 1, 9, 8, 6, 11, 10, 13, 14, 15, 5]
    assert len(w) == 144 and sorted(p) == list(range(1, n + 1))
    if any(gc_verify.is_subsequence(p, w[j:] + w[:j]) for j in range(len(w))):
        sys.exit("the permutation is covered")
    print("RESULT: for n = 17 the word (1..17)^4 (1..9) (17..1)^3 (17..2) of length 144 does not cover 3 7 4 2 12 16 17 1 9 8 6 11 10 13 14 15 5")


def exact():
    exe = build()
    values = []
    for n in range(2, 7):
        w = COVERS[n]
        m = len(w)
        if gc_verify.uncovered(n, w):
            sys.exit(f"n = {n}: the stored word is not a cover")
        parts = 4 if n == 6 else 1   # four processes for the one long search
        runs = [subprocess.Popen([exe, "exhaust", str(n), str(m - 1), str(i), str(parts)], stdout=subprocess.PIPE, text=True)
                for i in range(parts)]
        words = found = 0
        for r in runs:
            last = r.communicate()[0].strip().splitlines()[-1]
            if r.returncode != 0:
                sys.exit(f"n = {n}: the search failed")
            words += int(last.split("words=")[1].split()[0])
            found += int(last.split("covers=")[1].split()[0])
        if words != stirling2(m - 1, n) or found != 0:
            sys.exit(f"n = {n}, length {m - 1}: {words} words searched (expected {stirling2(m - 1, n)}), {found} covers")
        values.append(str(m))
    print("RESULT: m(2), ..., m(6) = " + ", ".join(values))


if __name__ == "__main__":
    sys.path.insert(0, HERE)
    {"covers": covers, "exact": exact, "odd": odd, "n15": n15, "n17": n17}[sys.argv[1]]()
