---
kind: computation
title: "All covers among the words made of ascending runs followed by descending runs, n = 7 to 19"
uses: [cyclic-cover, run-word-criterion]
check: python3 code/gc_types_table.py grouped
expect: "RESULT: covers among the grouped words, n = 7: 16, n = 9: 4, n = 11: 20, n = 13: 4, n = 15: 24, n = 17: 0, n = 19: 28, n = 17, length 145: 36"
timeout: 7200
bounds: "for each n: every cyclic word of length (n^2 - 1)/2 that is a concatenation of a ascending runs followed by b descending runs, with (a, b) = ((n+1)/4, (n+1)/4) for n = 4k + 3 and ((n+3)/4, (n-1)/4) for n = 4k + 1; runs are blocks of consecutive values with any ends. For n = 17 also length 145. code/gc_types.c decides every word exactly: by a permutation it does not cover (plain greedy test on the values), or by going through all its types. One program. Rests on the proposition run-word-criterion, whose proof is not refereed."
---

Call a cyclic word *grouped of shape $(a, b)$* if it is a concatenation of $a$ ascending runs followed by $b$ descending runs ([[run-word-criterion]]). The number of covers ([[cyclic-cover]]) of length $(n^2 - 1)/2$ among the grouped words is

| $n$ | shape | words | covers |
|---|---|---|---|
| 7 | (2, 2) | 330 | 16 |
| 9 | (3, 2) | 2 002 | 4 |
| 11 | (3, 3) | 12 376 | 20 |
| 13 | (4, 3) | 77 520 | 4 |
| 15 | (4, 4) | 490 314 | 24 |
| 17 | (5, 4) | 3 124 550 | 0 |
| 19 | (5, 5) | 20 030 010 | 28 |

For $n = 17$ and length 145, shape $(5, 4)$: 36 covers among 1 081 575 words.

## Notes
Run on 2026-12-05. The covers for $n = 19$ are in `code/runs/tscreen-19-covers.txt`, those of length 145 for $n = 17$ in `refs/covers-17-145.txt`.

For $n = 4k + 3$ the covers include $W_k = G(n, k, k+1)$ ([[cover-lemma]], [[gupta-3-mod-4]]) and, up to $n = 19$, $A_k$ ([[family-a-fails-23]]). For $n = 4k + 1$ the shapes in this table have $2k + 1$ runs: four covers for $n = 9$ and $13$, none for $n = 17$. The word of [[cover-lemma]] for $n = 4k + 1$ has $2k + 2$ runs and is not in this table ([[covers-17-21]]). All nine-run words for $n = 17$: [[screen-nine-17]].
