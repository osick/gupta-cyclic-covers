---
kind: computation
title: "For n = 23 the word (1..23)^5 (1..12) (23..1)^5 (23..2) of length 264 is not a cover"
uses: [cyclic-cover]
check: python3 code/gc_types_table.py a23
expect: "RESULT: for n = 23 the word (1..23)^5 (1..12) (23..1)^5 (23..2) of length 264 does not cover 1 4 3 2 7 6 5 13 14 15 16 17 9 8 12 11 10 19 18 20 21 22 23"
bounds: "one word and one permutation: the permutation is tested against all 264 rotations by the plain subsequence test of code/gc_verify.py"
---

For $n = 23$ the word $A_5 = (1..23)^5\,(1..12)\,(23..1)^5\,(23..2)$ of length $264 = (23^2 - 1)/2$ does not cover ([[cyclic-cover]]) the permutation

$$1\ 4\ 3\ 2\ 7\ 6\ 5\ 13\ 14\ 15\ 16\ 17\ 9\ 8\ 12\ 11\ 10\ 19\ 18\ 20\ 21\ 22\ 23 .$$

## Notes
$A_k = (1..n)^k (1..2k{+}2) (n..1)^k (n..2)$ with $n = 4k + 3$ is the form of Theorem 2 of Lecouturier and Zmiaikou (2012) with the middle run shortened to $1..(n+1)/2$. It is a cover for $k = 1, 2, 3, 4$ ([[covers-11-13]], [[covers-15]], [[covers-19]]) and fails here for $k = 5$. The word that works for all $k$ is $G(n, k, k+1)$ of [[cover-lemma]]. The permutation was found by `code/gc_types.c`. An attack by annealing over permutations (`code/gc_adv.c`, 600 CPU seconds) had found none: its silence is no evidence.
