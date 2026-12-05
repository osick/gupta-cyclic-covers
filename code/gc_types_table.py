#!/usr/bin/env python3
"""Exact checks of words built from runs with code/gc_types.c (by types of permutations, see its head).

  python3 code/gc_types_table.py test       the test of gc_types.c against the plain check, 600 random words
  python3 code/gc_types_table.py n15        n = 15: the two words of length 112
  python3 code/gc_types_table.py n17        n = 17: the words of length 145 in refs/covers-17-145.txt
  python3 code/gc_types_table.py family K   n = 4K + 3: the two words of length (n^2 - 1)/2 are covers
                                              A_K = (1..n)^K (1..2K+2) (n..1)^K (n..2)
                                              W_K = (K+2..n) (1..n)^K (n-1..1) (n..1)^(K-1) (n..K+1)
  python3 code/gc_types_table.py w K        only W_K
  python3 code/gc_types_table.py g N ...    the word G(n, K, c) of the cover theorem with K = floor(n/4) and
                                            c = (K+1) n - floor(n^2/4), of length 2 floor(n^2/4), for each N given
  python3 code/gc_types_table.py a23        A_5 (n = 23) does not cover one stated permutation; plain check
  python3 code/gc_types_table.py grouped    every word of length (n^2 - 1)/2 made of ascending runs followed by
                                            descending runs, for n = 7, ..., 19: the number of covers
  python3 code/gc_types_table.py nine17     n = 17: every word of length 144 made of nine runs, any directions

Every mode prints one line "RESULT: ..." if all words are covers, and stops with a message otherwise.
"""
import os
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)


def build():
    exe = os.path.join(ROOT, "tmp", "gc_types")
    os.makedirs(os.path.dirname(exe), exist_ok=True)
    subprocess.run(["gcc", "-O2", "-Wall", "-Wextra", "-o", exe, os.path.join(HERE, "gc_types.c")], check=True)
    return exe


def length(runs):
    return sum(abs(int(a) - int(b)) + 1 for a, b in (r.split("..") for r in runs))


def check(exe, n, runs, parts=1):
    """Number of types of the word; stops if a type is uncovered."""
    jobs = [subprocess.Popen([exe, "check", str(n)] + runs, stdout=subprocess.PIPE, text=True,
                             env=dict(os.environ, GC_PART=f"{i}/{parts}", GC_SHOW="1")) for i in range(parts)]
    types = 0
    for job in jobs:
        out = job.communicate()[0].strip()
        last = out.splitlines()[-1]
        if job.returncode != 0 or not last.endswith("uncovered types=0"):
            sys.exit(f"n = {n}, runs {' '.join(runs)}: {out}")
        types += int(last.split("types=")[1].split()[0])
    return types


def family_words(k):
    n = 4 * k + 3
    a = [f"1..{n}"] * k + [f"1..{2 * k + 2}"] + [f"{n}..1"] * k + [f"{n}..2"]
    w = [f"{k + 2}..{n}"] + [f"1..{n}"] * k + [f"{n - 1}..1"] + [f"{n}..1"] * (k - 1) + [f"{n}..{k + 1}"]
    return n, a, w


def family(k):
    exe = build()
    n, a, w = family_words(k)
    want = (n * n - 1) // 2
    if length(a) != want or length(w) != want:
        sys.exit("wrong length")
    parts = 1 if n < 23 else 4
    ta = check(exe, n, a, parts)
    tw = check(exe, n, w, parts)
    print(f"RESULT: n = {n}: A_{k} ({ta} types) and W_{k} ({tw} types) are covers of length {want}")


def w_only(k):
    exe = build()
    n, _, w = family_words(k)
    tw = check(exe, n, w, 1 if n < 23 else 4)
    print(f"RESULT: n = {n}: W_{k} ({tw} types) is a cover of length {length(w)}")


def g_words(ns):
    exe = build()
    done = []
    for n in ns:
        k = n // 4
        c = (k + 1) * n - n * n // 4
        if n % 4 == 0 or k < 1:
            sys.exit("n must be at least 5 and not a multiple of 4")
        runs = [f"{c + 1}..{n}"] + [f"1..{n}"] * k + [f"{n - 1}..1"] + [f"{n}..1"] * (k - 1) + [f"{n}..{c}"]
        if length(runs) != 2 * (n * n // 4):
            sys.exit("wrong length")
        types = check(exe, n, runs, 1 if n < 21 else 4)
        done.append(f"n = {n}: length {length(runs)}, {types} types")
    print("RESULT: G(n, K, c) is a cover for " + "; ".join(done))


def a23():
    sys.path.insert(0, HERE)
    import gc_verify
    n, a, _ = family_words(5)
    word = []
    for r in a:
        lo, hi = (int(v) for v in r.split(".."))
        word += list(range(lo, hi + 1)) if lo <= hi else list(range(lo, hi - 1, -1))
    p = [1, 4, 3, 2, 7, 6, 5, 13, 14, 15, 16, 17, 9, 8, 12, 11, 10, 19, 18, 20, 21, 22, 23]
    assert len(word) == 264 and sorted(p) == list(range(1, n + 1))
    if any(gc_verify.is_subsequence(p, word[j:] + word[:j]) for j in range(len(word))):
        sys.exit("the permutation is covered")
    print("RESULT: for n = 23 the word (1..23)^5 (1..12) (23..1)^5 (23..2) of length 264 does not cover "
          + " ".join(str(v) for v in p))


def screen(exe, n, dirs, m, parts=1):
    """Number of covers among the words with these directions and this length (exact, see gc_types.c)."""
    jobs = [subprocess.Popen([exe, "screen", str(n), dirs, str(m)], stdout=subprocess.PIPE, text=True,
                             env=dict(os.environ, GC_PART=f"{i}/{parts}")) for i in range(parts)]
    covers = 0
    for job in jobs:
        out = job.communicate()[0].strip().splitlines()
        if job.returncode != 0 or not out or not out[-1].startswith("DONE"):
            sys.exit(f"screen {n} {dirs} {m} failed")
        covers += sum(1 for line in out if line.startswith("COVER"))
    return covers


def grouped():
    exe = build()
    found = []
    for n in (7, 9, 11, 13, 15, 17, 19):
        up, down = ((n + 1) // 4, (n + 1) // 4) if n % 4 == 3 else ((n + 3) // 4, (n - 1) // 4)
        m = (n * n - 1) // 2
        found.append(f"n = {n}: {screen(exe, n, 'u' * up + 'd' * down, m, 4 if n == 19 else 1)}")
    found.append(f"n = 17, length 145: {screen(exe, 17, 'uuuuudddd', 145)}")
    print("RESULT: covers among the grouped words, " + ", ".join(found))


def nine17():
    exe = build()
    reps = set()
    for i in range(512):
        s = "".join("u" if i >> b & 1 else "d" for b in range(9))
        c = s.translate(str.maketrans("ud", "du"))
        reps.add(max(t[r:] + t[:r] for t in (s, s[::-1], c, c[::-1]) for r in range(9)))
    total = sum(screen(exe, 17, dirs, 144) for dirs in sorted(reps))
    print(f"RESULT: n = 17, length 144, nine runs: {len(reps)} patterns of directions, {total} covers")


def n15():
    exe = build()
    n, a, w = family_words(3)
    ta = check(exe, n, a)
    tw = check(exe, n, w)
    print(f"RESULT: two covers of length {length(a)} for n = {n} ({ta} and {tw} types)")


def n17():
    exe = build()
    with open(os.path.join(ROOT, "refs", "covers-17-145.txt")) as f:
        words = [line.split() for line in f if line.strip() and not line.startswith("#")]
    for runs in words:
        if length(runs) != 145:
            sys.exit(f"{' '.join(runs)}: length {length(runs)}")
        check(exe, 17, runs)
    print(f"RESULT: {len(words)} covers of length 145 for n = 17")


def test():
    out = subprocess.run([sys.executable, os.path.join(HERE, "gc_types_test.py"), "600", "7"], check=False, capture_output=True, text=True)
    if out.returncode != 0:
        sys.exit(out.stdout + out.stderr)
    print(out.stdout.strip().splitlines()[-1])


if __name__ == "__main__":
    mode = sys.argv[1]
    if mode == "family":
        family(int(sys.argv[2]))
    elif mode == "g":
        g_words([int(v) for v in sys.argv[2:]])
    elif mode == "w":
        w_only(int(sys.argv[2]))
    else:
        {"test": test, "n15": n15, "n17": n17, "a23": a23, "grouped": grouped, "nine17": nine17}[mode]()
