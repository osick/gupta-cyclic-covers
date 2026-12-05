---
kind: computation
title: "Covers of length 145 for n = 17"
uses: [cyclic-cover, run-word-criterion]
check: python3 code/gc_types_table.py n17
expect: "RESULT: 36 covers of length 145 for n = 17"
bounds: "the 36 words in refs/covers-17-145.txt; code/gc_types.c goes through all types of each (4 to 20 million per word, about a minute in all). One program. Rests on the proposition run-word-criterion, whose proof is not refereed."
---

For $n = 17$ the cyclic word $(1..17)^4\,(1..10)\,(17..1)^3\,(17..2)$ of length 145 is a cover ([[cyclic-cover]]), and so are the 35 other words in `refs/covers-17-145.txt`. So $m(17) \le 145$.

## Notes
Superseded on the same day: there is a cover of length 144 for $n = 17$, made of ten runs ([[covers-17-21]]). These 36 words are all covers of length 145 among the words of five ascending runs followed by four descending runs ([[screen-grouped]]); among such words none has length 144. Theorem 2 of Lecouturier and Zmiaikou (2012) gives 147.
