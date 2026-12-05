---
kind: definition
title: "Cyclic cover of the permutations of n letters, and m(n)"
lean: Gupta.IsCyclicCover
---

Let $n \ge 1$ and $m \ge 1$. A *cyclic word* of length $m$ over the letters $1, \dots, n$ is a sequence $w = (a_1, \dots, a_m)$ with all $a_i \in \{1, \dots, n\}$. Its *rotation* at $j$ ($1 \le j \le m$) is the word $a_j, a_{j+1}, \dots, a_m, a_1, \dots, a_{j-1}$. The word $w$ *covers* a permutation $p = (p_1, \dots, p_n)$ of $(1, \dots, n)$ if $p$ is a subsequence of some rotation of $w$: there are positions $i_1 < \dots < i_n$ in that rotation carrying the letters $p_1, \dots, p_n$. The word is a *cover* if it covers all $n!$ permutations. $m(n)$ is the least length of a cover.

## Notes
In Lean, letters are natural numbers and words are lists. `Gupta.IsCyclicCover n w` says: every letter of `w` is in $1, \dots, n$, and every list `p` that is a rearrangement of $1, \dots, n$ is a subsequence of `w.rotate r` for some `r`. $m(n)$ is not defined in Lean: "$m(n) \le L$" is stated there as "there is a cover of length $L$".

Three facts used throughout.
- A word covers a permutation if and only if it covers each cyclic shift of it. Proof: if $p_1, \dots, p_n$ sit at positions $i_1 < \dots < i_n$ of a rotation, read as positions on the doubled word, then $i_2 < \dots < i_n < i_1 + m$ lie in the window of length $m$ that starts at $i_2$, so $p_2, \dots, p_n, p_1$ is covered. So in a count it is enough to take the permutations that begin with 1.
- Renaming the letters by a bijection, and rotating, turn covers into covers.
- Inserting one letter anywhere into a cover gives a cover: every rotation of the old word is a subsequence of a rotation of the new one. So covers exist for every length $\ge m(n)$, and "no cover of length $m$" implies $m(n) > m$.
