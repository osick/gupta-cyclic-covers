# Gupta's conjecture on cyclic words that contain every permutation, for odd n

A cyclic word over the letters 1, ..., n *covers* a permutation if the permutation is a subsequence of some
rotation of the word. Let m(n) be the least length of a cyclic word that covers every permutation of 1, ..., n.
H. Gupta conjectured in 1981 that m(n) is at most n^2/2 (rounded down). Lecouturier and Zmiaikou proved this for
even n in 2012.

**Result of this project.** For every odd n >= 3 there is a cyclic word of length (n^2 - 1)/2 that covers every
permutation. For n >= 2, K >= 1 and 1 <= c <= n - 1 with (K + 1) n - c >= floor(n^2 / 4), the word

    G(n, K, c) = (c+1..n) (1..n)^K (n-1..1) (n..1)^(K-1) (n..c)

is such a cover; here (a..b) is the run of consecutive letters from a to b. For n = 4k + 1 take K = k and
c = 3k + 1, for n = 4k + 3 take K = k and c = k + 1.

**How far it is checked.** `mh status` in this folder prints the present state. On 2026-12-05: the proof in words
passed blind reviews by AI agents; the theorem on G(n, K, c) and the result for odd n are proved in Lean 4 with
Mathlib (`lean/`, final statement `Gupta.gupta_odd` in `lean/Gupta/Main.lean`; no `sorry`, standard axioms only).
On 2026-12-07 the author read the proofs in words of these two statements and signed them as correct
(`checks/cover-lemma/`, `checks/main/`); no other mathematician has read them yet. Exact computations that do not
use the proof confirm the words for every odd n from 7 to 23. A short paper is in `paper/main.pdf` (source
`paper/main.tex`); it is deposited at Zenodo, https://doi.org/10.5281/zenodo.25007485.

## How the result was found

The work was done December 2026 supported by Claude, model Fable 5.2, inside mathharness, at the author's
direction. No learning method was trained; the steps were searches by computer and then a proof.

1. Covers of length (n^2 - 1)/2 for n = 7 and 9 were found by simulated annealing over all words.
2. For n = 11 and 13 the search was restricted to words built from few runs (a..b), and tested exhaustively.
3. Two candidate forms for n = 4k + 3 came out of these words. One of them, close to the form of Lecouturier and
   Zmiaikou, is a cover for n = 7, 11, 15, 19 and fails for n = 23. For n = 17 no word of nine runs works; the
   cover has ten runs. This led to the word G(n, K, c).
4. A proof for n = 4k + 3 was written and reviewed, then the general theorem on G(n, K, c), then the Lean proof.

Searches that found nothing and families that failed are kept as statements in `blueprint/`
(`family-2012-fails-17`, `family-a-fails-23`, `screen-nine-17`) and in the notes of `blueprint/main.md`.

## A side result: Gupta's second conjecture fails at n = 7

Gupta also conjectured that, when the circle may be read in both directions, the least length is
floor((3n^2 + 4)/8). Hunter (2023) showed that this fails for all large n. An exhaustive search here (7 December
2026) shows that it fails already for n = 7: the least length is 19, not 18. Programs and records:
`code/two-directions/`. This computation is not a mathharness statement and was not reviewed.

## Where things are

| Where | What |
|---|---|
| `blueprint/` | Every statement with its proof: `cover-lemma.md` is the theorem on G(n, K, c), `main.md` the result for odd n. |
| `checks/` | The record of every review and every re-run computation. |
| `code/` | The programs behind the computations; `code/runs/` holds outputs of single long runs. |
| `code/two-directions/` | The search for Gupta's second conjecture (both reading directions), n up to 7. |
| `lean/` | The Lean project. |
| `refs/SOURCES.md` | The literature and earlier public work. |
| `PROBLEM.md` | The question and what was known. |

This is a [mathharness](https://github.com/osick/mathharness) project.
