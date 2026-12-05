---
kind: theorem
title: "Gupta's conjecture for odd n: m(n) is at most (n^2 - 1)/2"
uses: [cyclic-cover, word-g, cover-lemma]
lean: [Gupta.gupta_odd, Gupta.gupta_one_mod_four, Gupta.gupta_three_mod_four]
---

For every odd $n \ge 3$ there is a cover ([[cyclic-cover]]) of length $(n^2 - 1)/2$; that is, $m(n) \le \lfloor n^2/2 \rfloor$. For $n \ge 5$ the word $G(n, K, c)$ ([[word-g]]) of [[cover-lemma]] is such a cover, with $K = k$, $c = 3k + 1$ if $n = 4k + 1$ and $K = k$, $c = k + 1$ if $n = 4k + 3$:

$$n = 4k + 1:\quad (3k{+}2\,..\,n)\ (1..n)^k\ (n{-}1\,..\,1)\ (n..1)^{k-1}\ (n\,..\,3k{+}1), \qquad n = 4k + 3:\quad (k{+}2\,..\,n)\ (1..n)^k\ (n{-}1\,..\,1)\ (n..1)^{k-1}\ (n\,..\,k{+}1).$$

## Proof
$n = 3$: the cyclic word $1\,3\,2\,3$ of length $4 = (9-1)/2$ is a cover. Its rotations are $1323$, $3231$, $2313$, $3132$; the permutations $123$, $132$ are subsequences of $1323$, the permutations $213$, $231$ of $2313$, $312$ of $3132$ and $321$ of $3231$.

$n = 4k + 1$ with $k \ge 1$: put $K = k$ and $c = 3k + 1$. Then $K \ge 1$, $1 \le c \le 4k = n - 1$, and $(K+1)n - c = (k+1)(4k+1) - (3k+1) = 4k^2 + 2k = \lfloor (16k^2 + 8k + 1)/4 \rfloor = \lfloor n^2/4 \rfloor$. By [[cover-lemma]], $G(n, k, 3k+1)$ is a cover of length $(2k+2)(4k+1) - 2(3k+1) = 8k^2 + 4k = (n^2 - 1)/2$.

$n = 4k + 3$ with $k \ge 1$: put $K = k$ and $c = k + 1$. Then $K \ge 1$, $1 \le c \le n - 1$, and $(K+1)n - c = (k+1)(4k+3) - (k+1) = 4k^2 + 6k + 2 = \lfloor (16k^2 + 24k + 9)/4 \rfloor = \lfloor n^2/4 \rfloor$. By [[cover-lemma]], $G(n, k, k+1)$ is a cover of length $(2k+2)(4k+3) - 2(k+1) = (2k+2)(4k+2) = (n^2 - 1)/2$. $\qquad\blacksquare$

## Notes
Source of the conjecture: R. K. Guy, Unsolved Problems in Number Theory, 3rd ed. (2004), E22, where it is attributed to H. Gupta: $m(n) \le \lfloor n^2/2 \rfloor$ for all $n \ge 2$. For even $n$ it is a theorem of Lecouturier and Zmiaikou (2012). This statement is the odd part. Known before for odd $n \ge 7$: their general bound $n^2/2 + n/4 - 1$; covers of length $(n^2-1)/2$ for $n = 7, 9, 11$ in a public log of A. Ever-Hadani (29 August 2026, `refs/prior-2026/`), which also says "Proof status for odd n: OPEN"; and a claim $m(7) = 24$ (`DannyExperiments/seven-symbol-rosary`, 25 November 2026). A literature check on 2026-12-05 found no proof for all odd $n$ or for an infinite family; what it searched and what not is in `PROBLEM.md`.

State on 2026-12-05, evening: proved here, by [[cover-lemma]]. A blind review of the special case $n = 4k + 3$ ([[gupta-3-mod-4]]) passed; the general theorem is in review. Not read by a mathematician. Not formalised in Lean.

Exact computations that do not depend on the proof: $n = 7, 9$ in [[covers-7-8-9]], $n = 11, 13$ in [[covers-11-13]], $n = 15$ in [[covers-15]] and [[covers-15-types]], $n = 17, 21$ in [[covers-17-21]], $n = 19$ in [[covers-19]], $n = 23$ in [[covers-23]]. For $n = 27$ the word $G(27, 6, 7)$ of length 364 was checked once by `code/gc_types.c` on 2026-12-05 in six parts (208 491 053 056 types, none uncovered; outputs `code/runs/types-27-w6-part0.txt` to `part5.txt`); this run is not a recorded check. The values $m(2), \dots, m(6)$: [[exact-small]].

What stays open: the exact value of $m(n)$ for $n \ge 7$. Gupta's bound is not sharp for even $n$ ($m(6) = 17 < 18$, and the 2012 paper has a cover of length 31 for $n = 8$); for $n = 7$ a public claim of 2026-11-25 says it is sharp ($m(7) = 24$, lower bound by exhaustive search, not checked here); for odd $n \ge 9$ it is not known.

History of the day. Morning: covers for $n = 7, 9$ by annealing. Afternoon: run-words for $n = 11, 13$; two candidate forms for $n = 4k + 3$. For $n = 17$ no nine-run word of length 144 is a cover ([[screen-nine-17]], [[screen-grouped]]); the cover of length 144 has ten runs.

Searches that found nothing (not proofs): no cover of length 23 for $n = 7$ in 600 CPU seconds of annealing (best: 14 permutations uncovered, twice), none of length 31 for $n = 8$ in a short run (the 2012 paper has one, so a search that finds nothing here means little).

A first restricted family. For $n = 6$ there are covers of length 18 made of three blocks $B, \sigma(B), \sigma^2(B)$, where $B$ is a permutation of $1, \dots, 6$ and $\sigma = (1\,2\,3)$ renames the letters: 30 such covers with first letter 1, for example $1\,2\,4\,3\,5\,6 \mid 2\,3\,4\,1\,5\,6 \mid 3\,1\,4\,2\,5\,6$. The same family for $n = 8$ (four blocks, $B$ a permutation of $1, \dots, 8$, $\sigma$ any letter permutation with $\sigma^4 = 1$, eight cycle types tried, 5 040 blocks each) contains no cover; the best word leaves 128 permutations uncovered. So this rule does not extend from 6 to 8 as it stands.
