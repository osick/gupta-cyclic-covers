# Gupta's cyclic words that contain every permutation

Draft of 2026-12-05, written by the agent from the note `~/math/conjectures/conjectures/gupta-permutation-cover.md`.
The owner has not accepted it yet (`mh problem accept`).

## The question

Let $n \ge 2$. A cyclic word of length $m$ over the letters $1, \dots, n$ is a sequence $a_1, \dots, a_m$ read with
indices modulo $m$. It **covers** a permutation $p$ of $(1, \dots, n)$ if $p$ is a subsequence (not necessarily of
consecutive letters) of the window $a_j, a_{j+1}, \dots, a_{j+m-1}$ for at least one $j$. It is a **cover** if it covers
all $n!$ permutations. Let $m(n)$ be the least length of a cover.

Gupta conjectured $m(n) \le \lfloor n^2/2 \rfloor$ for all $n \ge 2$ (R. K. Guy, Unsolved Problems in Number Theory,
3rd ed. 2004, E22). Guy's example for $n = 5$ is $1\,2\,3\,4\,5\,4\,3\,2\,1\,5\,4\,5$, of length 12.

Since 2012 the conjecture is a theorem for even $n$ (see "What is known"). The open part is **odd $n \ge 7$**.

Questions, in this order:

1. For which odd $n \ge 7$ can a cover of length $\lfloor n^2/2 \rfloor = (n^2 - 1)/2$ be exhibited?
2. Is there a rule that builds such a cover for every odd $n$? With a proof, this completes Gupta's conjecture.
3. Exact values $m(n)$ for $n \ge 7$ (the OEIS has $n \le 6$).

## What would count as an answer

- A proof of the conjecture for all odd $n$: a construction with a proof that it covers.
- A counterexample: an odd $n$ with a proof that no cover of length $(n^2 - 1)/2$ exists.
- Partial results worth having: explicit covers of length $(n^2-1)/2$ for $n = 7, 9, 11, 13, \dots$, each checked by a
  program that tries every permutation; a general bound for odd $n$ better than $n^2/2 + n/4 - 1$; a further term
  of OEIS A373728.

## What is known

- E. Lecouturier and D. Zmiaikou, "On a conjecture of H. Gupta", Discrete Math. 312 (2012), 1444-1452,
  arXiv:1009.5106 (copy in `refs/lecouturier-zmiaikou-2010/`). They call a cover a *rosary* and $m(n)$ $r(n)$.
  - Theorem 1: for $n = 4k$ the word $(1, \dots, n)^k (1, n, n-1, \dots, 2)^k$, and for $n = 4k + 2$ the word
    $(1, \dots, n)^{k+1} (1, n, \dots, 2)^k$, is a cover. So $m(n) \le n^2/2$ for even $n$.
  - Theorem 2: for $n = 4k + 1$ the word $(1..n)^k (1..3k) (n..1)^{k-1} (n..2)$, and for $n = 4k + 3$ the word
    $(1..n)^k (1..3k{+}2) (n..1)^k (n..2)$, is a cover. So $m(n) < n^2/2 + n/4 - 1$ for odd $n$: 25 for $n = 7$,
    41 for $n = 9$, 62 for $n = 11$, 86 for $n = 13$, against Gupta's 24, 40, 60, 84.
  - They show by examples for $n = 21$ and $33$ that their form of word cannot reach $n^2/2$ for odd $n$.
  - Covers of length 17 for $n = 6$ and 31 for $n = 8$, so the bound is not sharp for these even $n$.
  - $m(n) \sim n^2/2$.
- OEIS A373728 (2024): $m(2), \dots, m(6) = 2, 4, 8, 12, 17$, keyword "more".
- M. Engen and V. Vatter, "Containing all permutations", Amer. Math. Monthly 128 (2021), arXiv:1810.08252: the
  conjecture is "proved in the case where n is even"; nothing on odd $n$. They also record Gupta's second
  conjecture: if the circle may be read in both directions, length $3n^2/8 + 1/2$ suffices.
- OpenAlex lists three works citing the 2012 paper (2011, 2021, 2023); none treats odd $n$ (titles read, the 2021
  survey opened). Searched on 2026-12-05. Not read: Gupta's paper of 1981.
- Found by a second search on 2026-12-05, evening (copies in `refs/prior-2026/`); neither is peer reviewed:
  - A. Ever-Hadani, repository `adamhadani/superpatterns`, log of 2026-08-29: covers of Gupta's length for
    $n = 7, 9, 11$, of the form $(1..n)^a (1..(n{+}1)/2) (n..1)^b (n..2)$; $n = 13$ left running; "Proof status for
    odd n: OPEN".
  - `DannyExperiments/seven-symbol-rosary`, 2026-11-25: claims $m(7) = 24$ and $m(6) = 17$ by an exhaustive search
    for the lower bounds (not checked here).
  - Z. Hunter, "An asymptotically tight lower bound for superpatterns with small alphabets", Combinatorial Theory
    3(2) 2023, arXiv:2108.05474: $m(n) \ge n^2/2 - n^{7/4+o(1)}$, and Gupta's second conjecture is false for large
    $n$. (As reported by the search; the paper was not opened here.)
  - No proof for odd $n$, for an infinite family of odd $n$, or of a better general bound was found. Searched: works
    citing the 2012 paper and the 2021 survey (OpenAlex, Semantic Scholar), arXiv titles and abstracts, OEIS,
    MathOverflow, GitHub repositories. Not searched: Google Scholar, MathSciNet, zbMATH, full texts.
- The first search of 2026-12-05 (morning) missed the two GitHub sources.
- The owner's note of November 2026 did not know the 2012 paper and treated the whole conjecture as open.

## Out of scope

The linear problem (the shortest word containing all permutations as subsequences) and superpermutations
(permutations as consecutive blocks).
