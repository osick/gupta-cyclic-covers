---
kind: computation
title: "m(2), ..., m(6) = 2, 4, 8, 12, 17"
uses: [cyclic-cover]
check: python3 code/gc_table.py exact
expect: "RESULT: m(2), ..., m(6) = 2, 4, 8, 12, 17"
bounds: "n from 2 to 6. For each n: the stored word of length m(n) is checked against all n! permutations and all rotations; every word of length m(n) - 1 that contains all n letters, up to renaming of the letters, is tested (for n = 6: 2 734 926 558 words of length 16). About 12 minutes of processor time, in four processes."
---

The least length $m(n)$ of a cover ([[cyclic-cover]]) is $2, 4, 8, 12, 17$ for $n = 2, 3, 4, 5, 6$.

## Proof
Upper bounds: the words in `refs/covers.json` for $n = 2, \dots, 6$ have these lengths and are covers; `code/gc_verify.py` tries every rotation for every permutation.

Lower bounds: let $m = m(n) - 1$ be the length to exclude. A cover contains every letter (a permutation contains every letter). Renaming the letters keeps covers ([[cyclic-cover]], Notes), so if a cover of length $m$ exists, one exists whose letters first occur in the order $1, 2, \dots, n$. `gc exhaust n m` goes through exactly the words of length $m$ that contain all $n$ letters with first occurrences in this order; their number is the Stirling number of the second kind $S(m, n)$, and the script compares the number of words searched with it. For each word the program looks for an uncovered permutation and stops at the first. It finds one for every word. Hence no cover of length $m$ exists, and none shorter, because inserting a letter into a cover gives a cover.

The counting program `code/gc.c` uses one shortcut: for a permutation with first letter $a$ only the rotations that start at an occurrence of $a$ are tried. This loses nothing: if the permutation is a subsequence of the rotation at $j$, and $q$ is the first occurrence of $a$ at or after $j$ (cyclically), the same positions lie in the rotation at $q$.

## Notes
These are the five terms of OEIS A373728 (2024); this computation confirms them independently. The 2012 paper of Lecouturier and Zmiaikou has covers of length 17 for $n = 6$.

Numbers of covers of the least length with letters first occurring in increasing order: 1, 2, 66, 245 for $n = 2, 3, 4, 5$ (these count each cover once per rotation that keeps this order; they are not numbers of classes under rotation).

The program was compared with the plain Python count on 500 random words with $n \le 6$ (2026-12-05): no difference.
