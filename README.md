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
Mathlib (`lean/`, final statement `Gupta.gupta_odd` in `lean/Gupta/Main.lean`; no `sorry`, standard axioms only);
no mathematician has read the proof in words yet. Exact computations that do not use the proof confirm the words
for every odd n from 7 to 23. A draft of a short paper is in `paper/main.tex`.

## Where things are

| Where | What |
|---|---|
| `blueprint/` | Every statement with its proof: `cover-lemma.md` is the theorem on G(n, K, c), `main.md` the result for odd n. |
| `checks/` | The record of every review and every re-run computation. |
| `code/` | The programs behind the computations; `code/runs/` holds outputs of single long runs. |
| `lean/` | The Lean project. |
| `refs/SOURCES.md` | The literature and earlier public work. |
| `PROBLEM.md` | The question and what was known. |

This is a [mathharness](https://github.com/osick/mathharness) project.
