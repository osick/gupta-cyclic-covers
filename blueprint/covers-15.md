---
kind: computation
title: "Two covers of length 112 for n = 15"
uses: [cyclic-cover]
check: python3 code/gc_table.py n15
expect: "RESULT: two covers of length 112 for n = 15"
timeout: 9000
bounds: "the two words named in the statement; the C program code/gc.c counts the uncovered permutations among the 14! = 87 178 291 200 permutations that begin with 1. That is enough because coverage is the same for all cyclic shifts of a permutation (see the statement cyclic-cover). About 90 minutes, two processes. A second program with another method gives the same result: see the statement covers-15-types."
---

For $n = 15$ the cyclic words

$$(1..15)^3\,(1..8)\,(15..1)^3\,(15..2) \qquad\text{and}\qquad (5..15)\,(1..15)^3\,(14..1)\,(15..1)^2\,(15..4)$$

of length $112 = (15^2 - 1)/2$ are covers ([[cyclic-cover]]). Here $(a..b)$ is the run $a, a+1, \dots, b$ or $a, a-1, \dots, b$, and a power repeats a run. So $m(15) \le 112$: Gupta's bound $\lfloor n^2/2 \rfloor$ holds for $n = 15$.

## Notes
First counted on 2026-12-05 (`code/runs/count-15-family.txt`, `code/runs/count-15-w3.txt`: 0 of 1 307 674 368 000 for each word).

The first word is the form of Theorem 2 of Lecouturier and Zmiaikou (2012) with the middle run shortened from $1..11$ to $1..8$; their theorem gives length 115. The second is $W_3$ of [[gupta-3-mod-4]].

The program `code/gc.c` agrees with the plain check `code/gc_verify.py` for the words with $n \le 9$ ([[covers-7-8-9]]) and with a second method for $n = 11$ ([[covers-11-13]]). For $n = 15$ the second method is in [[covers-15-types]].
