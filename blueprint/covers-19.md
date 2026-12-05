---
kind: computation
title: "Two covers of length 180 for n = 19"
uses: [cyclic-cover, run-word-criterion]
check: python3 code/gc_types_table.py family 4
expect: "RESULT: n = 19: A_4 (33747490 types) and W_4 (46293504 types) are covers of length 180"
bounds: "the two words named in the statement; code/gc_types.c goes through all types (about 10 seconds). One program. Rests on the proposition run-word-criterion, whose proof is not refereed; the program is tested against the plain check for n up to 8 (types-test) and agrees with the count over permutations for n = 15 (covers-15-types)."
---

For $n = 19$ the cyclic words

$$A_4 = (1..19)^4\,(1..10)\,(19..1)^4\,(19..2) \qquad\text{and}\qquad W_4 = (6..19)\,(1..19)^4\,(18..1)\,(19..1)^3\,(19..5)$$

of length $180 = (19^2 - 1)/2$ are covers ([[cyclic-cover]]). So $m(19) \le 180$: Gupta's bound $\lfloor n^2/2 \rfloor$ holds for $n = 19$.

## Notes
Theorem 2 of Lecouturier and Zmiaikou (2012) gives length 184 for $n = 19$. $W_4$ is the word of [[gupta-3-mod-4]].
