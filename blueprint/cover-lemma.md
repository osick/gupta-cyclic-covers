---
kind: theorem
title: "The word G(n, K, c) is a cover when (K + 1) n - c is at least floor(n^2/4)"
uses: [cyclic-cover, word-g, run-word-criterion]
lean: Gupta.G_isCyclicCover
---

Write $(a..b)$ for the run $a, a+1, \dots, b$ if $a \le b$ and $a, a-1, \dots, b$ if $a > b$. Let $n \ge 2$, $K \ge 1$ and $c$ be integers with $1 \le c \le n - 1$ and

$$(K + 1)\,n - c \;\ge\; \lfloor n^2/4 \rfloor .$$

Then the cyclic word over the letters $1, \dots, n$ ([[word-g]])

$$G(n, K, c) = (c{+}1\,..\,n)\ (1..n)^K\ (n{-}1\,..\,1)\ (n..1)^{K-1}\ (n\,..\,c)$$

is a cover ([[cyclic-cover]]). Its length is $(2K + 2)\,n - 2c$.

## Proof
*Length.* The $2K + 2$ runs have lengths $n-c$, $n$ ($K$ times), $n-1$, $n$ ($K-1$ times), $n-c+1$. The sum is $(2K+2)n - 2c$.

*Names for the runs.* In cyclic order the runs are

- $a_0 = (c{+}1..n)$, ascending, range $\{c+1, \dots, n\}$;
- $U_1, \dots, U_K$, ascending, full range;
- $d_0 = (n{-}1..1)$, descending, range $\{1, \dots, n-1\}$;
- $D_1, \dots, D_{K-1}$, descending, full range;
- $d_1 = (n..c)$, descending, range $\{c, \dots, n\}$.

So there are $K + 1$ ascending runs followed by $K + 1$ descending runs. By [[run-word-criterion]] (a) it is enough to find, for every permutation $p$ of $1, \dots, n$, a cyclic shift of $p$ and a cut of it into $2K + 2$ consecutive pieces (some may be empty) that fit the runs $a_0, U_1, \dots, U_K, d_0, D_1, \dots, D_{K-1}, d_1$ in this order: each piece monotone in the direction of its run with values in its range.

*Blocks.* Read $p$ cyclically. Let $y$ be the number of $i$ modulo $n$ with $p_i > p_{i+1}$ (descents) and $x = n - y$ the number with $p_i < p_{i+1}$ (ascents); $x, y \ge 1$. Cutting the cycle at the $y$ descents gives $y$ maximal ascending blocks $B_1, \dots, B_y$, in cyclic order, indices modulo $y$, of lengths $\lambda_1, \dots, \lambda_y \ge 1$ with $\sum \lambda_i = n$. The last letter of $B_i$ is greater than the first letter of $B_{i+1}$.

*Case $y \le K$.* The shift $B_1 B_2 \cdots B_y$ of $p$ fits: $B_j$ goes into $U_j$, all other pieces are empty.

*Case $y \ge K + 1$.* Call a value *small* if it is $\le c$ and *big* otherwise. For a block $B_i$ let $\pi_i$ be the sequence of its small letters and $\sigma_i$ the sequence of its big letters; since $B_i$ ascends, $B_i = \pi_i \sigma_i$. Put $s_i = |\pi_i|$, $t_i = |\sigma_i|$ and

$$f(i) = t_i + \lambda_{i+1} + \dots + \lambda_{i+K}, \qquad g(i) = f(i) + [\,c \text{ is a letter of } B_i\,].$$

The blocks $B_i, B_{i+1}, \dots, B_{i+K}$ are $K + 1$ different blocks because $y \ge K + 1$.

*Step 1: some $i$ has $g(i) \ge x + 1$.* Sum over $i = 1, \dots, y$. $\sum_i t_i = n - c$, the number of big values. $\sum_i (\lambda_{i+1} + \dots + \lambda_{i+K}) = Kn$, because every block $B_j$ is counted for the $K$ indices $i = j-1, \dots, j-K$, which are different modulo $y$. The value $c$ lies in exactly one block. So

$$\sum_{i=1}^{y} g(i) = (n - c) + Kn + 1 = (K+1)\,n - c + 1 \;\ge\; \lfloor n^2/4 \rfloor + 1 .$$

On the other hand $x y = y(n - y) \le \lfloor n^2/4 \rfloor$ for every integer $y$. So $\sum_i g(i) > xy$, and some $i$ has $g(i) > x$, that is $g(i) \ge x + 1$. Fix such an $i$.

*Step 2: the cut.* The cyclic order of the letters of $p$ is $\pi_i \sigma_i B_{i+1} \cdots B_{i-1}$, so

$$\sigma_i \;\; B_{i+1} \;\cdots\; B_{i+K} \;\; R, \qquad R = B_{i+K+1} \cdots B_{i-1}\, \pi_i ,$$

is a cyclic shift of $p$; here $R$ consists of the $y - K - 1$ blocks not yet used (none if $y = K + 1$) followed by $\pi_i$. Put $\sigma_i$ into $a_0$ and $B_{i+j}$ into $U_j$ for $j = 1, \dots, K$. These pieces fit: $\sigma_i$ ascends and its values are $\ge c + 1$; the $U_j$ have full range.

Cut $R$ into its maximal descending stretches $Q_1, \dots, Q_r$ ($r = 0$ if $R$ is empty). We show that $r \le K + 1$ and that they fit the descending runs.

*Step 3: the number $r$.* $R$ has $n - f(i)$ letters. It is the concatenation of $y - K - 1 + [s_i > 0]$ non-empty ascending sequences (the blocks and, if not empty, $\pi_i$), and between two consecutive ones there is a descent: between blocks by maximality, and between $B_{i-1}$ and $\pi_i$ because $\pi_i$ begins with the first letter of $B_i$ when $s_i > 0$. So the number of ascents inside $R$ is

$$\mathrm{asc}(R) = n - f(i) - (y - K - 1) - [s_i > 0] = x + K + 1 - f(i) - [s_i > 0],$$

and $r = \mathrm{asc}(R) + 1$ if $R$ is not empty.

- If $c$ is a letter of $B_i$: then $s_i > 0$ and $f(i) = g(i) - 1 \ge x$, so $\mathrm{asc}(R) \le K$.
- If $c$ is not a letter of $B_i$: $f(i) = g(i) \ge x + 1$, so $\mathrm{asc}(R) \le K - [s_i > 0]$.

In both cases $r \le K + 1$.

*Step 4: the pieces fit.* Put $Q_1$ into $d_0$, $Q_2, \dots, Q_K$ into $D_1, \dots, D_{K-1}$ and, if $r = K + 1$, $Q_{K+1}$ into $d_1$; pieces not named are empty. All $Q_j$ descend. Two ranges have to be checked.

$d_0$ lacks the value $n$. If $y \ge K + 2$, the first letter of $R$ is the first letter of $B_{i+K+1}$, which is less than the last letter of $B_{i+K}$, so it is not $n$; the other letters of $Q_1$ are smaller still. If $y = K + 1$, then $R = \pi_i$ has only values $\le c \le n - 1$.

$d_1$ lacks the values $1, \dots, c - 1$. It is used only if $r = K + 1$, that is $\mathrm{asc}(R) = K$. By Step 3 this leaves two possibilities.

- $c$ is a letter of $B_i$. Then $c$ is the last letter of $\pi_i$, being the greatest small value, and so the last letter of $R$ and of $Q_{K+1}$. As $Q_{K+1}$ descends, all its values are $\ge c$.
- $c$ is not a letter of $B_i$ and $s_i = 0$. Then $R$ is not empty and ends with the last letter $e$ of $B_{i-1}$, and $e$ is greater than the first letter of $B_i$, which is big. So $e \ge c + 2$, and all values of the descending piece $Q_{K+1}$, which ends with $e$, are $\ge c + 2$.

So the shift is cut into pieces that fit the runs in order, and $G(n, K, c)$ covers $p$. $\qquad\blacksquare$

## Notes
Found on 2026-12-05. The shortest words the theorem gives have $c = (K+1)n - \lfloor n^2/4 \rfloor$ and length $2\lfloor n^2/4 \rfloor$; that $c$ lies between 1 and $n - 1$ for $K = \lfloor n/4 \rfloor$ when $n \ge 5$ is not a multiple of 4:

| $n$ | $K$ | $c$ | length |
|---|---|---|---|
| $4k + 1$ | $k$ | $3k + 1$ | $(n^2 - 1)/2$ |
| $4k + 2$ | $k$ | $2k + 1$ | $n^2/2$ |
| $4k + 3$ | $k$ | $k + 1$ | $(n^2 - 1)/2$ |

For odd $n$ this is Gupta's bound: [[main]]. For $n = 4k + 2$ it is the bound that Lecouturier and Zmiaikou (2012) proved for all even $n$, with another word. For $n = 4k$ the choice would be $c = n$, which the theorem does not allow; the shortest word the theorem gives for $n = 4k$ is $G(n, k, n-1)$ of length $n^2/2 + 2$ (with $K = k$ the condition asks $c \le 4k$, so $c = n - 1$; $K < k$ is impossible and $K > k$ is longer).

The inequality in Step 1 has no room to spare for these $c$: $\sum_i g(i)$ exceeds $\lfloor n^2/4 \rfloor$ by exactly 1, and that 1 comes from the single value $c$, the least value of $d_1$ and the greatest value missing from $a_0$.

How it was found: the word for $n = 11$ came out of an exhaustive search over six-run words; exact checks by types showed that this form holds up to $n = 23$ while another fails there ([[family-a-fails-23]]); the proof was first written for $n = 4k + 3$ ([[gupta-3-mod-4]], which is the case $K = k$, $c = k + 1$), then for general $c$.

Checks that do not depend on this proof: exact computations for $n = 15, 17, 19, 21, 23$ in [[covers-15]], [[covers-15-types]], [[covers-19]], [[covers-23]], [[covers-17-21]]. A test of the proof's own cut, permutation by permutation: [[proof-cut-test]].
