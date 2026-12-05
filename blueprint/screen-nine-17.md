---
kind: computation
title: "For n = 17 no word made of nine runs is a cover of length 144"
uses: [cyclic-cover, run-word-criterion]
check: python3 code/gc_types_table.py nine17
expect: "RESULT: n = 17, length 144, nine runs: 23 patterns of directions, 0 covers"
timeout: 7200
bounds: "every cyclic word of length 144 over 1..17 that is a concatenation of nine runs (blocks of consecutive values, ascending or descending, any ends): 23 patterns of directions, one from each class under rotation of the word, reversal of the word and reversal of the letters, 3 124 550 words each. code/gc_types.c decides every word exactly. One program. Rests on the proposition run-word-criterion, whose proof is not refereed. Words that are not concatenations of nine runs are not covered by this search."
---

For $n = 17$ no cyclic word of length $144 = (17^2 - 1)/2$ that is a concatenation of nine runs ([[run-word-criterion]]) is a cover ([[cyclic-cover]]).

## Notes
Run on 2026-12-05 (`code/runs/tscreen-17-144-all.txt`). A run has at most 17 letters, so a run-word of length 144 has at least nine runs. Words of ten or more runs (with at least 26 letters left out) and words that are not run-words were not searched. A cover of length 144 for $n = 17$ exists; it has ten runs ([[covers-17-21]], [[cover-lemma]]). So the search here shows only that nine runs are not enough, although five, seven and eight runs are enough for $n = 9, 13, 15$.

Rotation of the word, reversal of the word and reversal of the letters map run-words of nine runs to run-words of nine runs and covers to covers; they act on the pattern of directions by rotation, by reversal with exchange of the two directions, and by exchange of the two directions. So one pattern from each class is enough.
