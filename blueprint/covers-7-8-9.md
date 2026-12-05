---
kind: computation
title: "Covers of length 24, 32 and 40 for n = 7, 8 and 9"
uses: [cyclic-cover]
check: python3 code/gc_table.py covers
expect: "RESULT: covers verified, lengths n = 2: 2, n = 3: 4, n = 4: 8, n = 5: 12, n = 6: 17, n = 7: 24, n = 8: 32, n = 9: 40"
bounds: "the eight words in refs/covers.json; for each, every permutation of its letters against every rotation, by code/gc_verify.py (standard library, no shortcut). Says nothing about shorter words for n = 7, 8, 9."
---

There are covers ([[cyclic-cover]]) of length $24 = \lfloor 49/2 \rfloor$ for $n = 7$, of length $32 = \lfloor 64/2 \rfloor$ for $n = 8$ and of length $40 = \lfloor 81/2 \rfloor$ for $n = 9$. So $m(7) \le 24$ and $m(9) \le 40$, and Gupta's bound $\lfloor n^2/2 \rfloor$ holds for $n = 7$ and $n = 9$. Theorem 2 of Lecouturier and Zmiaikou (2012) gives 25 and 41; covers of length 24 and 40 were posted before by A. Ever-Hadani (log of 29 August 2026, `refs/prior-2026/`), so these two bounds are not new here. For $n = 8$ the length 32 is their Theorem 1, and they give a cover of length 31; the word here is only a test of the search.

The words are in `refs/covers.json`. For $n = 7$:
$3\,7\,4\,2\,5\,6\,1\,4\,2\,7\,3\,6\,5\,2\,4\,7\,3\,1\,6\,5\,2\,4\,6\,1$.

## Notes
Found on 2026-12-05 by simulated annealing over all words (`gc anneal`), objective: the number of uncovered permutations. CPU seconds until the first cover, one processor: $n = 7$: 0.4; $n = 8$: 8, 13, 20 and 91 for four seeds; $n = 9$: 253 for the first of six seeds.
