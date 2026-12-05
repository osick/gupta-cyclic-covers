---
kind: computation
title: "Covers of length 144 for n = 17 and of length 220 for n = 21"
uses: [cyclic-cover, run-word-criterion]
check: python3 code/gc_types_table.py g 17 21
expect: "RESULT: G(n, K, c) is a cover for n = 17: length 144, 4151808 types; n = 21: length 220, 283098112 types"
timeout: 3600
bounds: "the two words named in the statement; code/gc_types.c goes through all types (about a minute of processor time, four processes for n = 21). One program. Rests on the proposition run-word-criterion; does not use the cover theorem."
---

The cyclic words

$$(14..17)\,(1..17)^4\,(16..1)\,(17..1)^3\,(17..13) \qquad\text{and}\qquad (17..21)\,(1..21)^5\,(20..1)\,(21..1)^4\,(21..16)$$

are covers ([[cyclic-cover]]) for $n = 17$ and $n = 21$. Their lengths are $144 = (17^2 - 1)/2$ and $220 = (21^2 - 1)/2$. So $m(17) \le 144$ and $m(21) \le 220$.

## Notes
These are the words $G(17, 4, 13)$ and $G(21, 5, 16)$ of [[cover-lemma]]; the check here goes through the types and does not use that theorem. Each has $2k + 2$ runs ($n = 4k + 1$): ten and twelve. A word of nine runs cannot do it for $n = 17$: [[screen-nine-17]]. Theorem 2 of Lecouturier and Zmiaikou (2012) gives 147 and 224.
