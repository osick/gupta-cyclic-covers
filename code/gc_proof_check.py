#!/usr/bin/env python3
"""Test of the proof that the word G(n, K, c) is a cover: the proof's own cut, permutation by permutation.
Standard library only; shares no code with the C programs.

  python3 code/gc_proof_check.py            the fixed test: all permutations with first letter 1 for
                                            n = 5, 6, 7, 9, 10, 11; 200 000 random permutations for each
                                            n from 13 to 43 that is not a multiple of 4
  python3 code/gc_proof_check.py N COUNT    COUNT random permutations for one n

The word (a..b is a run, a power repeats it), for K >= 1 and 1 <= c <= n - 1:
  G(n, K, c) = (c+1..n) (1..n)^K (n-1..1) (n..1)^(K-1) (n..c)             length (2K + 2) n - 2c
Here K = floor(n/4) and c = (K + 1) n - floor(n^2/4), which gives length 2 floor(n^2/4):
  n = 4k + 1: c = 3k + 1;   n = 4k + 2: c = 2k + 1;   n = 4k + 3: c = k + 1.

For a permutation p, read cyclically, the proof names a place to start and a cut into pieces, one per run. This
program builds that cut exactly as the proof says and then checks, with no reference to the proof,
  - that the pieces, read in order, are a cyclic shift of p,
  - that each piece is monotone in the direction of its run and has its values in the range of its run,
  - that the shift is a subsequence of the word read from its first run (plain subsequence test).
It also checks the inequality the proof derives: the index i it needs exists.
"""
import itertools
import random
import sys


def word_runs(n):
    """The runs of G(n, K, c) as (low, high, ascending), and K and c."""
    k = n // 4
    c = (k + 1) * n - n * n // 4
    if n % 4 == 0 or k < 1:
        raise SystemExit("n must be at least 5 and not a multiple of 4")
    assert 1 <= c <= n - 1
    runs = [(c + 1, n, True)] + [(1, n, True)] * k + [(1, n - 1, False)] + [(1, n, False)] * (k - 1) + [(c, n, False)]
    return runs, k, c


def ascending_blocks(p):
    """The maximal ascending blocks of p read cyclically, starting after some descent."""
    n = len(p)
    start = next(i for i in range(n) if p[i - 1] > p[i])
    q = p[start:] + p[:start]
    blocks = [[q[0]]]
    for v in q[1:]:
        if v > blocks[-1][-1]:
            blocks[-1].append(v)
        else:
            blocks.append([v])
    return blocks


def proof_cut(p, runs, k, c):
    """The pieces the proof assigns to the runs, in the order of the runs."""
    n = len(p)
    blocks = ascending_blocks(p)
    y = len(blocks)
    x = n - y
    if y <= k:
        return [[]] + blocks + [[] for _ in range(len(runs) - 1 - y)]
    ndesc = k + 1
    need = x + 1                                      # the proof: some i has g(i) >= x + 1
    for i in range(y):
        big = [v for v in blocks[i] if v > c]
        small = [v for v in blocks[i] if v <= c]
        window = [blocks[(i + d) % y] for d in range(1, k + 1)]
        g = len(big) + sum(len(b) for b in window) + (1 if c in blocks[i] else 0)
        if g >= need:
            break
    else:
        raise AssertionError(f"no index i with g(i) >= {need}: {p}")
    rest = [v for d in range(k + 1, y) for v in blocks[(i + d) % y]] + small
    pieces = []
    for v in rest:                                    # maximal descending stretches
        if pieces and v < pieces[-1][-1]:
            pieces[-1].append(v)
        else:
            pieces.append([v])
    if len(pieces) > ndesc:
        raise AssertionError(f"{len(pieces)} descending pieces, only {ndesc} runs: {p}")
    return [big] + window + pieces + [[] for _ in range(ndesc - len(pieces))]


def is_subsequence(p, word):
    it = iter(word)
    return all(letter in it for letter in p)


def check(p, runs, k, c):
    n = len(p)
    cut = proof_cut(p, runs, k, c)
    assert len(cut) == len(runs)
    flat = [v for piece in cut for v in piece]
    assert len(flat) == n and any(flat == p[j:] + p[:j] for j in range(n)), f"not a cyclic shift: {p}"
    for piece, (low, high, ascending) in zip(cut, runs):
        assert all(low <= v <= high for v in piece), f"value outside the run: {p}"
        assert all((a < b) == ascending for a, b in itertools.pairwise(piece)), f"piece not monotone: {p}"
    word = [v for low, high, ascending in runs for v in (range(low, high + 1) if ascending else range(high, low - 1, -1))]
    assert is_subsequence(flat, word), f"not a subsequence: {p}"
    return len(word)


def run_all(n):
    runs, k, c = word_runs(n)
    count = 0
    for tail in itertools.permutations(range(2, n + 1)):
        length = check([1] + list(tail), runs, k, c)
        count += 1
    return count, length


def run_random(n, count, rng):
    runs, k, c = word_runs(n)
    p = list(range(1, n + 1))
    for t in range(count):
        if t % 4 == 0:
            rng.shuffle(p)
        else:                                         # permutations with about n/2 descents in blocks: the tight case
            p = []
            pool = list(range(1, n + 1))
            rng.shuffle(pool)
            while pool:
                size = min(len(pool), rng.choice((1, 2, 2, 2, 3, 3, 4)))
                p += sorted(pool[:size], reverse=rng.random() < 0.3)
                pool = pool[size:]
        length = check(p, runs, k, c)
    return length


def main():
    rng = random.Random(1)
    if len(sys.argv) == 3:
        n, count = int(sys.argv[1]), int(sys.argv[2])
        length = run_random(n, count, rng)
        print(f"RESULT: n = {n}, word of length {length}: the proof's cut is valid for {count} random permutations")
        return
    done = []
    for n in (5, 6, 7, 9, 10, 11):
        count, length = run_all(n)
        assert length == 2 * (n * n // 4)
        done.append(f"n = {n} (length {length}): all {count}")
    for n in range(13, 44):
        if n % 4:
            length = run_random(n, 200000, rng)
            assert length == 2 * (n * n // 4)
    print("RESULT: the proof's cut is valid for " + ", ".join(done) + " permutations with first letter 1, and for 200000 random permutations for each n from 13 to 43 that is not a multiple of 4")


if __name__ == "__main__":
    main()
