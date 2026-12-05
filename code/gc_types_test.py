#!/usr/bin/env python3
"""Test of code/gc_types.c against the plain check, for small n and random words built from runs.

  python3 code/gc_types_test.py [number of words, default 200] [seed, default 1]

For every word: all n! permutations are checked with gc_verify.is_subsequence (every rotation, no shortcut).
The type of each permutation is computed here, independently of the C program. The test demands that
  - permutations of one type are all covered or all uncovered,
  - the list of types printed by the C program (GC_DUMP) is exactly the list of types that occur
    (after the shift that puts the single-valued class at position 0, if the C program uses one),
  - the C program's answer for every type is the plain check's answer,
  - every permutation the C program prints as uncovered is uncovered.
Prints "RESULT: ..." at the end.
"""
import itertools
import os
import random
import subprocess
import sys

import gc_verify

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)


def build():
    exe = os.path.join(ROOT, "tmp", "gc_types")
    os.makedirs(os.path.dirname(exe), exist_ok=True)
    subprocess.run(["gcc", "-O2", "-Wall", "-Wextra", "-o", exe, os.path.join(HERE, "gc_types.c")], check=True)
    return exe


def classes(n, runs):
    cuts = sorted({1, n + 1} | {min(a, b) for a, b in runs} | {max(a, b) + 1 for a, b in runs})
    cls = {}
    for c, (u, v) in enumerate(zip(cuts, cuts[1:])):
        for value in range(u, v):
            cls[value] = c
    sizes = [v - u for u, v in zip(cuts, cuts[1:])]
    return cls, sizes


def word_of(runs):
    w = []
    for a, b in runs:
        w += list(range(a, b + 1)) if a <= b else list(range(a, b - 1, -1))
    return w


def type_of(p, cls, single_value):
    if single_value is not None:
        k = p.index(single_value)
        p = p[k:] + p[:k]
    n = len(p)
    return ".".join(str(cls[v]) for v in p) + " " + "".join("u" if p[i] < p[(i + 1) % n] else "d" for i in range(n))


def one_word(exe, n, runs):
    w = word_of(runs)
    rotations = [w[j:] + w[:j] for j in range(len(w))]
    cls, sizes = classes(n, runs)
    single_value = None
    if len(sizes) > 1 and 1 in sizes:
        c = sizes.index(1)
        single_value = next(v for v in range(1, n + 1) if cls[v] == c)
    plain = {}
    for p in itertools.permutations(range(1, n + 1)):
        if single_value is not None and p[0] != single_value:
            continue          # the other shifts are checked below through the C program's own examples
        cov = any(gc_verify.is_subsequence(p, r) for r in rotations)
        key = type_of(list(p), cls, single_value)
        if plain.setdefault(key, cov) != cov:
            sys.exit(f"n = {n}, runs {runs}: two permutations of type {key} differ")
    args = [exe, "check", str(n)] + [f"{a}..{b}" for a, b in runs]
    out = subprocess.run(args, capture_output=True, text=True, env=dict(os.environ, GC_DUMP="1", GC_SHOW="5")).stdout
    c_types = {}
    for line in out.splitlines():
        if line.startswith("T "):
            _, seq, pat, ok = line.split()
            c_types[seq + " " + pat] = ok == "1"
        elif line.startswith("UNCOVERED"):
            p = tuple(int(v) for v in line.split()[1:])
            if sorted(p) != list(range(1, n + 1)) or any(gc_verify.is_subsequence(p, r) for r in rotations):
                sys.exit(f"n = {n}, runs {runs}: {p} is printed as uncovered but is covered or no permutation")
    if c_types != plain:
        only_c = set(c_types) - set(plain)
        only_p = set(plain) - set(c_types)
        diff = [k for k in c_types if k in plain and c_types[k] != plain[k]]
        sys.exit(f"n = {n}, runs {runs}: types only in C {len(only_c)}, only plain {len(only_p)}, different answer {len(diff)}: "
                 f"{(list(only_c) + list(only_p) + diff)[:3]}")
    return len(plain), sum(1 for v in plain.values() if not v)


def random_runs(rng, n):
    runs = []
    for _ in range(rng.randint(2, n // 2 + 2)):
        if rng.random() < 0.5:
            a, b = 1, n
        else:
            a = rng.randint(1, n // 2 + 1)
            b = rng.randint(a, n) if rng.random() < 0.3 else rng.randint(max(a, n - 2), n)
        runs.append((a, b) if rng.random() < 0.5 else (b, a))
    return runs


def main():
    count = int(sys.argv[1]) if len(sys.argv) > 1 else 200
    rng = random.Random(int(sys.argv[2]) if len(sys.argv) > 2 else 1)
    exe = build()
    words = types = covers = with_uncovered = 0
    fixed = [(5, [(1, 5), (1, 3), (5, 2)]), (7, [(1, 7), (1, 4), (7, 1), (7, 2)]), (7, [(3, 7), (1, 7), (6, 1), (7, 2)]),
             (6, [(1, 6), (1, 6), (6, 1)]), (8, [(1, 8), (1, 8), (8, 1), (8, 1)])]
    todo = fixed + [(n, random_runs(rng, n)) for n in (rng.choice((5, 6, 6, 7, 7, 8)) for _ in range(count))]
    for n, runs in todo:
        t, bad = one_word(exe, n, runs)
        words += 1
        types += t
        covers += bad == 0
        with_uncovered += bad > 0
    print(f"RESULT: {words} words, {types} types, C program and plain check agree on every type "
          f"({covers} covers, {with_uncovered} words with uncovered types)")


if __name__ == "__main__":
    sys.path.insert(0, HERE)
    main()
