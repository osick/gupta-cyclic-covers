---
kind: computation
title: "A cover of length 264 for n = 23"
uses: [cyclic-cover, run-word-criterion]
check: python3 code/gc_types_table.py w 5
expect: "RESULT: n = 23: W_5 (3125302272 types) is a cover of length 264"
timeout: 3600
bounds: "the one word named in the statement; code/gc_types.c goes through all 3 125 302 272 types (about 8 minutes of processor time, four processes). One program. Rests on the proposition run-word-criterion, whose proof is not refereed."
---

For $n = 23$ the cyclic word

$$W_5 = (7..23)\,(1..23)^5\,(22..1)\,(23..1)^4\,(23..6)$$

of length $264 = (23^2 - 1)/2$ is a cover ([[cyclic-cover]]). So $m(23) \le 264$: Gupta's bound $\lfloor n^2/2 \rfloor$ holds for $n = 23$.

## Notes
Theorem 2 of Lecouturier and Zmiaikou (2012) gives length 269 for $n = 23$. $W_5$ is the word of [[gupta-3-mod-4]]. The other form, $A_5$, is not a cover: [[family-a-fails-23]].
