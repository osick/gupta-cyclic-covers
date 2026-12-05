---
kind: theorem
title: "Gupta's bound for n = 4k + 3: the word W_k is a cover of length (n^2 - 1)/2"
uses: [cyclic-cover, run-word-criterion]
---

Let $k \ge 1$ and $n = 4k + 3$. Write $(a..b)$ for the run $a, a+1, \dots, b$ if $a \le b$ and $a, a-1, \dots, b$ if $a > b$. The cyclic word

$$W_k = (k{+}2\,..\,n)\ (1..n)^k\ (n{-}1\,..\,1)\ (n..1)^{k-1}\ (n\,..\,k{+}1)$$

is a cover ([[cyclic-cover]]). Its length is $(2k+2)(n-1) = (n^2-1)/2$. So $m(n) \le (n^2 - 1)/2 = \lfloor n^2/2 \rfloor$ for every $n \equiv 3 \pmod 4$, $n \ge 7$.

## Proof
*Length.* The $2k + 2$ runs have lengths $n-k-1$, $n$ ($k$ times), $n-1$, $n$ ($k-1$ times), $n-k$. The sum is $(2k+2)n - (2k+2) = (2k+2)(4k+2) = (n-1)(n+1)/2$.

*Names for the runs.* In cyclic order the runs are

- $a_0 = (k{+}2..n)$, ascending, range $\{k+2, \dots, n\}$;
- $U_1, \dots, U_k$, ascending, full range;
- $d_0 = (n{-}1..1)$, descending, range $\{1, \dots, n-1\}$;
- $D_1, \dots, D_{k-1}$, descending, full range;
- $d_1 = (n..k{+}1)$, descending, range $\{k+1, \dots, n\}$.

So there are $k + 1$ ascending runs followed by $k + 1$ descending runs. By [[run-word-criterion]] (a) it is enough to find, for every permutation $p$, a cyclic shift of $p$ and a cut of it into $2k + 2$ consecutive pieces (some may be empty) that fit the runs $a_0, U_1, \dots, U_k, d_0, D_1, \dots, D_{k-1}, d_1$ in this order: each piece monotone in the direction of its run with values in its range.

*Blocks.* Read $p$ cyclically. Let $y$ be the number of $i$ modulo $n$ with $p_i > p_{i+1}$ (descents) and $x = n - y$ the number with $p_i < p_{i+1}$ (ascents); $x, y \ge 1$. Cutting the cycle at the $y$ descents gives $y$ maximal ascending blocks $B_1, \dots, B_y$, in cyclic order, indices modulo $y$, of lengths $\lambda_1, \dots, \lambda_y \ge 1$ with $\sum \lambda_i = n$. The last letter of $B_{i}$ is greater than the first letter of $B_{i+1}$.

*Case $y \le k$.* The shift $B_1 B_2 \cdots B_y$ of $p$ fits: $B_j$ goes into $U_j$, all other pieces are empty.

*Case $y \ge k + 1$.* Call a value *small* if it is $\le k + 1$ and *big* otherwise. For a block $B_i$ let $\pi_i$ be the sequence of its small letters and $\sigma_i$ the sequence of its big letters; since $B_i$ ascends, $B_i = \pi_i \sigma_i$. Put $s_i = |\pi_i|$, $t_i = |\sigma_i|$ and

$$f(i) = t_i + \lambda_{i+1} + \dots + \lambda_{i+k}, \qquad g(i) = f(i) + [\,k+1 \text{ is a letter of } B_i\,].$$

The blocks $B_i, B_{i+1}, \dots, B_{i+k}$ are $k + 1$ different blocks because $y \ge k + 1$.

*Step 1: some $i$ has $g(i) \ge x + 1$.* Summing over $i = 1, \dots, y$: $\sum_i t_i = n - k - 1$ (the number of big values), $\sum_i (\lambda_{i+1} + \dots + \lambda_{i+k}) = kn$, and the value $k + 1$ lies in exactly one block. So

$$\sum_{i=1}^{y} g(i) = (n - k - 1) + kn + 1 = (k+1)(4k+3) - k = 4k^2 + 6k + 3 .$$

On the other hand $x y = y(4k + 3 - y) \le (2k+1)(2k+2) = 4k^2 + 6k + 2$ for every integer $y$. So $\sum_i g(i) > xy$, and some $i$ has $g(i) > x$, that is $g(i) \ge x + 1$. Fix such an $i$.

*Step 2: the cut.* The cyclic order of the letters of $p$ is $\pi_i \sigma_i B_{i+1} \cdots B_{i-1}$, so

$$\sigma_i \;\; B_{i+1} \;\cdots\; B_{i+k} \;\; R, \qquad R = B_{i+k+1} \cdots B_{i-1}\, \pi_i ,$$

is a cyclic shift of $p$; here $R$ consists of the $y - k - 1$ blocks not yet used (none if $y = k + 1$) followed by $\pi_i$. Put $\sigma_i$ into $a_0$ and $B_{i+j}$ into $U_j$ for $j = 1, \dots, k$. These pieces fit: $\sigma_i$ ascends and its values are $\ge k + 2$; the $U_j$ have full range.

Cut $R$ into its maximal descending stretches $Q_1, \dots, Q_r$ ($r = 0$ if $R$ is empty). We show that $r \le k + 1$ and that they fit the descending runs.

*Step 3: the number $r$.* $R$ has $n - f(i)$ letters. It is the concatenation of $y - k - 1 + [s_i > 0]$ non-empty ascending sequences (the blocks and, if not empty, $\pi_i$), and between two consecutive ones there is a descent: between blocks by maximality, and between $B_{i-1}$ and $\pi_i$ because $\pi_i$ begins with the first letter of $B_i$ when $s_i > 0$. So the number of ascents inside $R$ is

$$\mathrm{asc}(R) = n - f(i) - (y - k - 1) - [s_i > 0] = x + k + 1 - f(i) - [s_i > 0],$$

and $r = \mathrm{asc}(R) + 1$ if $R$ is not empty.

- If $k + 1$ is a letter of $B_i$: then $s_i > 0$ and $f(i) = g(i) - 1 \ge x$, so $\mathrm{asc}(R) \le k$.
- If $k + 1$ is not a letter of $B_i$: $f(i) = g(i) \ge x + 1$, so $\mathrm{asc}(R) \le k - [s_i > 0]$.

In both cases $r \le k + 1$.

*Step 4: the pieces fit.* Put $Q_1$ into $d_0$, $Q_2, \dots, Q_k$ into $D_1, \dots, D_{k-1}$ and, if $r = k + 1$, $Q_{k+1}$ into $d_1$; pieces not named are empty. All $Q_j$ descend. Two ranges have to be checked.

$d_0$ lacks the value $n$. If $y \ge k + 2$, the first letter of $R$ is the first letter of $B_{i+k+1}$, which is less than the last letter of $B_{i+k}$, so it is not $n$; the other letters of $Q_1$ are smaller still. If $y = k + 1$, then $R = \pi_i$ has only values $\le k + 1 < n$.

$d_1$ lacks the values $1, \dots, k$. It is used only if $r = k + 1$, that is $\mathrm{asc}(R) = k$. By Step 3 this leaves two possibilities.

- $k + 1$ is a letter of $B_i$. Then $k + 1$ is the last letter of $\pi_i$, the greatest small value, and so the last letter of $R$ and of $Q_{k+1}$. As $Q_{k+1}$ descends, all its values are $\ge k + 1$.
- $k + 1$ is not a letter of $B_i$ and $s_i = 0$. Then $R$ is not empty and ends with the last letter $e$ of $B_{i-1}$, and $e$ is greater than the first letter of $B_i$, which is big. So $e \ge k + 3$, and all values of the descending piece $Q_{k+1}$, which ends with $e$, are $\ge k + 3$.

So the shift is cut into pieces that fit the runs in order, and $W_k$ covers $p$. $\qquad\blacksquare$

## Notes
Found on 2026-12-05. This is the case $K = k$, $c = k + 1$ of [[cover-lemma]], which was found an hour later and has the same proof with $c$ in place of $k + 1$; [[main]] rests on the general theorem, not on this statement. Kept because a blind review of this text passed (`checks/gupta-3-mod-4/`).
