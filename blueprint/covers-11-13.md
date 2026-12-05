---
kind: computation
title: "Covers of length 60 and 84 for n = 11 and 13"
uses: [cyclic-cover]
check: python3 code/gc_table.py odd
expect: "RESULT: covers of length 60 for n = 11 and of length 84 for n = 13"
bounds: "the two words for n = 11 and 13 in refs/covers.json; the C program code/gc.c counts the uncovered permutations among all 11! and all 13! (6 227 020 800), without the first-letter shortcut. About 7 minutes on one processor. One program; for n = 11 a second method (code/gc_fast.py) agrees."
---

The word $(1..11)^2\,(1..6)\,(11..1)^2\,(11..2)$ of length $60 = (11^2 - 1)/2$ is a cover ([[cyclic-cover]]) for $n = 11$, and the word $(1..13)^3\,(1..7)\,(13..1)^2\,(13..2)$ of length $84 = (13^2 - 1)/2$ is a cover for $n = 13$. Here $(a..b)$ is the run $a, a+1, \dots, b$ or $a, a-1, \dots, b$, and a power repeats a run. So $m(11) \le 60$ and $m(13) \le 84$: Gupta's bound $\lfloor n^2/2 \rfloor$ holds for $n = 11$ and $13$.

## Notes
Not new for $n = 11$: the same word is in a public log of A. Ever-Hadani of 29 August 2026 (`refs/prior-2026/`), verified there; the word for $n = 13$ is named there with its check still running.

Both words have the form of Theorem 2 of Lecouturier and Zmiaikou (2012) with the middle run shortened to $1..(n+1)/2$; their theorem has $1..6$ for $n = 9$, $1..8$ for $n = 11$ and $1..9$ for $n = 13$, which gives the lengths 41, 62 and 86. The same shortened form gives the covers for $n = 5, 7, 9$. It fails for $n = 17$ ([[family-2012-fails-17]]), and the paper shows that it fails for $n = 21$ and $33$.

All covers of length 60 for $n = 11$ that are a concatenation of at most 6 runs (396 032 words tried, first run ascending): 60 words in 3 classes under rotation, reversal of the word and reversal of the letters. Representatives: $(6..11)(1..11)^2(10..1)(11..1)^2$, which is the form above; $(4..11)(1..11)^2(10..1)(11..1)(11..3)$, see [[gupta-3-mod-4]]; $(3..11)(1..11)(1..9)(10..1)(11..1)(11..2)$. File `code/runs/runs-11-60-6.txt` (not kept in git).

For $n = 13$, among the 77 520 words of four ascending runs followed by three descending runs, a short search for an uncovered permutation leaves only the form above and its mirror images.
