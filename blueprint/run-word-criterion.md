---
kind: proposition
title: "Whether a word built from runs covers a permutation depends only on the permutation's type"
uses: [cyclic-cover]
---

A *run* is a word $a, a+1, \dots, b$ (ascending) or $b, b-1, \dots, a$ (descending) with $1 \le a \le b \le n$; its *range* is $\{a, \dots, b\}$. A *run-word* is a cyclic word $w = R_0 R_1 \cdots R_{S-1}$ that is a concatenation of $S \ge 1$ runs. Indices of runs are read modulo $S$. Let $p$ be a permutation of $1, \dots, n$, $n \ge 2$.

**(a) Pieces.** $w$ covers $p$ ([[cyclic-cover]]) if and only if there are a cyclic shift $x = (x_1, \dots, x_n)$ of $p$, an index $j$ and a cut of $x$ into $S$ consecutive pieces $x = P_1 P_2 \cdots P_S$ (pieces may be empty) such that for every $i$ the piece $P_i$ is monotone in the direction of the run $R_{j+i-1}$ and all its values lie in the range of that run.

**(b) Greedy.** For a given shift $x$ and index $j$ such a cut exists if and only if the following procedure puts all $n$ letters. It goes through the runs $R_j, R_{j+1}, \dots, R_{j+S-1}$ in this order, each once. Start with the run $R_j$, empty. Take $x_1, x_2, \dots$ in turn. A letter is *put into the current run* if it lies in the range of the run and either the run holds no letter yet or the letter continues the run's direction after the letter before it. Otherwise pass to the next run, which is empty, and try again; if the current run is $R_{j+S-1}$, there is no next run and the procedure fails.

**(c) Types.** Cut $\{1, \dots, n\}$ before every lower end $a$ and after every upper end $b$ of a run of $w$; the pieces are the *classes*. The *type* of $p$ is the sequence of the classes of $p_1, \dots, p_n$ together with, for every $i$ modulo $n$, whether $p_i < p_{i+1}$. Two permutations of the same type are both covered by $w$ or both not covered.

**(d) The types that occur.** Suppose there are at least two classes. A sequence $c_1, \dots, c_n$ of classes and a choice of "$<$" or "$>$" for every $i$ modulo $n$ is the type of some permutation if and only if every class $c$ occurs as often as it has values, and for all $i$ with $c_i \ne c_{i+1}$ the choice is "$<$" exactly if the values of $c_i$ are less than those of $c_{i+1}$.

## Proof
A sequence of distinct letters is a subsequence of a run exactly if its letters lie in the range of the run and it is monotone in the run's direction, because the run holds every value of its range once, in monotone order.

(a) Let a shift $x$, an index $j$ and a cut as stated be given. The rotation of $w$ that begins with the first letter of $R_j$ is $R_j R_{j+1} \cdots R_{j+S-1}$, and $x = P_1 \cdots P_S$ is a subsequence of it. So $w$ covers $x$. Then $w$ covers every cyclic shift of $x$, in particular $p$: let $x_1, \dots, x_n$ sit at the positions $i_1 < \dots < i_n$ of the periodic word $\cdots www \cdots$ (the letter at position $q$ is the letter of $w$ at position $q$ modulo $m$, where $m$ is the length of $w$), inside a window of length $m$. For $2 \le t \le n$ the positions $i_t < \dots < i_n < i_1 + m < \dots < i_{t-1} + m$ carry $x_t, \dots, x_n, x_1, \dots, x_{t-1}$ and lie in the window of length $m$ that starts at $i_t$, because $i_{t-1} < i_t$. So this shift is a subsequence of a rotation of $w$. Conversely let $p$ be a subsequence of a rotation of $w$. That rotation begins inside some run: with $R_j = R' R''$ ($R'$ possibly empty) it is $R'' R_{j+1} \cdots R_{j+S-1} R'$. The letters of $p$ fall into consecutive pieces $Q_0$ (in $R''$), $Q_1, \dots, Q_{S-1}$ (in $R_{j+1}, \dots, R_{j+S-1}$) and $Q_S$ (in $R'$). The cyclic shift $x = Q_S Q_0 Q_1 \cdots Q_{S-1}$ of $p$ has the cut $P_1 = Q_S Q_0$, $P_i = Q_{i-1}$ for $i \ge 2$; here $Q_S Q_0$ is a subsequence of $R' R'' = R_j$.

(b) Number the runs $R_j, \dots, R_{j+S-1}$ as $1, \dots, S$. If the procedure puts all letters, the letters put into each run form a cut as in (a); runs that were passed over get empty pieces. Conversely let a cut $P_1 \cdots P_S$ exist, and let $h(t)$ be the number of the piece that holds $x_t$. Claim: the procedure puts every $x_t$, into a run of number $g(t) \le h(t)$. For $t = 1$: the procedure passes over runs until $x_1$ lies in the range, and $x_1$ lies in the range of run $h(1)$. Step from $t$ to $t+1$: if $h(t+1) > g(t)$, the procedure reaches run $h(t+1)$ empty at the latest, and $x_{t+1}$ lies in its range, so $g(t+1) \le h(t+1)$. If $h(t+1) = g(t)$, then $h(t) = g(t)$ too, since $g(t) \le h(t) \le h(t+1)$; so $x_t$ and $x_{t+1}$ lie in the same piece, $x_{t+1}$ lies in the range of that run and continues its direction after $x_t$, and the procedure keeps $x_{t+1}$ in the current run. In both cases the procedure does not need a run beyond number $h(t+1) \le S$, so it does not fail.

(c) The procedure in (b) asks of a letter only whether it lies in the range of a run, which is decided by its class, and whether it is greater or less than the letter before it. The types of the cyclic shifts of $p$ are the cyclic shifts of the type of $p$. So by (a) and (b) the type decides.

(d) Necessity is clear. Sufficiency: the positions of one class form stretches of neighbouring positions (cyclically; no stretch is the whole cycle, as there are two classes). For a stretch of length $L$ with a prescribed pattern of rises and falls, take $1, \dots, L$ and reverse every maximal falling part; this arrangement has the pattern. Give the stretches of a class disjoint blocks of consecutive values of the class and arrange each block in this way. Inside a stretch the pattern holds by construction, and between neighbours of different classes it holds because the classes are intervals.

## Notes
For a word with a single class (all runs are $1..n$) the two patterns "all $<$" and "all $>$" around the cycle do not occur; `code/gc_types.c` leaves them out.

Use: `code/gc_types.c` decides whether a run-word is a cover by going through all types instead of all permutations. For $n = 19$ and the word of [[gupta-3-mod-4]] these are about $4 \cdot 10^7$ types instead of $19! \approx 1.2 \cdot 10^{17}$ permutations. The program is tested against the plain check in [[types-test]].
