#!/usr/bin/env python3
"""Does a cyclic word cover every permutation? A check that does not go through the permutations one by one.

  python3 code/gc_fast.py N W_1 ... W_M          letters 1..N
  python3 code/gc_fast.py N --runs 1..9 1..9 1..5 9..1 9..2

Method. Fix a permutation p and read it letter by letter. For every rotation that starts at an occurrence q of the
first letter, keep the position reached by the greedy embedding of the letters read so far ("cur") and the end of
the window ("lim" = q + m); a rotation is dropped when the embedding leaves its window. What the rest of p can
still achieve depends only on the set of letters already used and on the set of pairs (cur, lim). So the search
runs over these states instead of over permutations and remembers the states from which every completion is
covered. A pair is dropped if another pair is at least as good (not further along, and with a window that ends
no earlier). Positions are taken in the word written twice; a pair with cur >= m is moved back by m.

Prints "RESULT: n = N, length M, cover" or "RESULT: ... not a cover, uncovered: <a permutation>".
Standard library only. The plain check is code/gc_verify.py; the two agree on every word tried (see blueprint).
"""
import sys


def parse_runs(tokens):
    w = []
    for tok in tokens:
        a, b = (int(x) for x in tok.split(".."))
        w.extend(range(a, b + 1) if a <= b else range(a, b - 1, -1))
    return w


def find_uncovered(n, w):
    """None if w is a cover, else a permutation (tuple of letters 1..n) that is not covered."""
    m = len(w)
    w0 = [x - 1 for x in w]
    L = 2 * m
    nx = [None] * (L + 1)
    nx[L] = [L] * n
    for pos in range(L - 1, -1, -1):
        row = nx[pos + 1][:]
        row[w0[pos % m]] = pos
        nx[pos] = row
    full = (1 << n) - 1
    good = set()
    sys.setrecursionlimit(10000)

    def norm(pairs):
        # drop dominated pairs; move pairs with cur >= m back by m
        pairs = sorted({(c - m, l - m) if c >= m else (c, l) for c, l in pairs})
        out = []
        for c, l in pairs:                    # increasing cur
            while out and out[-1][1] <= l and out[-1][0] >= c:
                out.pop()
            if not out or l > out[-1][1]:     # a pair further along is kept only if its window ends later
                out.append((c, l))
        return tuple(out)

    def rec(used, state, prefix):
        if used == full:
            return None
        key = (used, state)
        if key in good:
            return None
        for b in range(n):
            if used >> b & 1:
                continue
            nxt = []
            for c, l in state:
                t = nx[c][b]
                if t < l:
                    nxt.append((t + 1, l))
            if not nxt:
                rest = [x for x in range(n) if not (used >> x & 1) and x != b]
                return prefix + [b] + rest
            bad = rec(used | 1 << b, norm(nxt), prefix + [b])
            if bad is not None:
                return bad
        good.add(key)
        return None

    for a in range(n):
        starts = [(q + 1, q + m) for q in range(m) if w0[q] == a]
        if not starts:
            return tuple([a + 1] + [x + 1 for x in range(n) if x != a])
        bad = rec(1 << a, norm(starts), [a])
        if bad is not None:
            return tuple(x + 1 for x in bad)
    find_uncovered.states = len(good)
    return None


def main():
    n = int(sys.argv[1])
    w = parse_runs(sys.argv[3:]) if sys.argv[2] == "--runs" else [int(x) for x in sys.argv[2:]]
    bad = find_uncovered(n, w)
    if bad is None:
        print(f"RESULT: n = {n}, length {len(w)}, cover ({find_uncovered.states} states)")
    else:
        print(f"RESULT: n = {n}, length {len(w)}, not a cover, uncovered: {' '.join(map(str, bad))}")
        sys.exit(1)


if __name__ == "__main__":
    main()
