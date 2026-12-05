#!/usr/bin/env python3
"""Exact check that a cyclic word covers every permutation. Independent of gc.c; standard library only.

  python3 code/gc_verify.py N W_1 W_2 ... W_M        letters 1..N

A cyclic word w of length M covers a permutation p of 1..N if p is a subsequence of some rotation of w.
The check tries every rotation for every permutation, with no shortcut.
Prints "RESULT: n = N, length M, all N! permutations covered" or the number of uncovered ones.
"""
import itertools
import sys


def is_subsequence(p, word):
    it = iter(word)
    return all(letter in it for letter in p)


def uncovered(n, w):
    rotations = [w[j:] + w[:j] for j in range(len(w))]
    return [p for p in itertools.permutations(range(1, n + 1)) if not any(is_subsequence(p, r) for r in rotations)]


def main():
    n = int(sys.argv[1])
    w = [int(x) for x in sys.argv[2:]]
    if not w or any(not 1 <= x <= n for x in w):
        sys.exit("letters must be between 1 and n")
    missing = uncovered(n, w)
    if missing:
        print(f"RESULT: n = {n}, length {len(w)}, {len(missing)} permutations not covered, for example {missing[0]}")
        sys.exit(1)
    print(f"RESULT: n = {n}, length {len(w)}, all {len(list(itertools.permutations(range(n))))} permutations covered")


if __name__ == "__main__":
    main()
