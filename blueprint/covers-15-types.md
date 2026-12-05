---
kind: computation
title: "The two covers of length 112 for n = 15, by a second method"
uses: [cyclic-cover, run-word-criterion]
check: python3 code/gc_types_table.py n15
expect: "RESULT: two covers of length 112 for n = 15 (470010 and 674560 types)"
bounds: "the two words of the statement covers-15; code/gc_types.c goes through all 470 010 and all 674 560 types. Rests on the proposition run-word-criterion, whose proof is not refereed."
---

For $n = 15$ every type ([[run-word-criterion]]) of the words $(1..15)^3 (1..8) (15..1)^3 (15..2)$ and $(5..15) (1..15)^3 (14..1) (15..1)^2 (15..4)$ is covered. So both are covers ([[cyclic-cover]]) of length 112, as in [[covers-15]], where the permutations are counted by another program.

## Notes
The two programs share no code. `code/gc.c` walks through the permutations and follows the positions in the word; `code/gc_types.c` walks through the types and cuts them into pieces.
