---
kind: computation
title: "For n = 17 the word (1..17)^4 (1..9) (17..1)^3 (17..2) of length 144 is not a cover"
uses: [cyclic-cover]
check: python3 code/gc_table.py n17
expect: "RESULT: for n = 17 the word (1..17)^4 (1..9) (17..1)^3 (17..2) of length 144 does not cover 3 7 4 2 12 16 17 1 9 8 6 11 10 13 14 15 5"
bounds: "one word and one permutation: the permutation is tested against all 144 rotations by the plain subsequence test of code/gc_verify.py"
---

For $n = 17$ the word $(1..17)^4\,(1..9)\,(17..1)^3\,(17..2)$ of length $144 = (17^2 - 1)/2$ does not cover ([[cyclic-cover]]) the permutation $3\ 7\ 4\ 2\ 12\ 16\ 17\ 1\ 9\ 8\ 6\ 11\ 10\ 13\ 14\ 15\ 5$.

## Notes
This is the form that gives covers of Gupta's length for $n = 5, 9, 13$ ([[covers-11-13]]). Lecouturier and Zmiaikou (2012) show the same failure for $n = 21$ and $n = 33$; $n = 17$ is the first $n = 4k + 1$ where it fails. The permutation was found by `code/gc_adv.c` (annealing over permutations) in 7 CPU seconds.

A cover of length 144 for $n = 17$ was found later the same day; it has ten runs, not nine ([[covers-17-21]]).

Later on 2026-12-05 the screening by annealing that was recorded here was replaced by exact searches: [[screen-grouped]] (no cover of length 144 among the words of five ascending and four descending runs; 36 covers of length 145), [[screen-nine-17]] (no cover of length 144 among all words of nine runs) and [[covers-17-145]].
