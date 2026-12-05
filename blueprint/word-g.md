---
kind: definition
title: "Runs and the word G(n, K, c)"
lean: [Gupta.up, Gupta.down, Gupta.G]
---

For integers $1 \le a \le b$ the *ascending run* $(a..b)$ is the word $a, a+1, \dots, b$, and the *descending run* $(b..a)$ is the word $b, b-1, \dots, a$. For a word $X$ and $K \ge 0$, $X^K$ is $X$ written $K$ times in a row ($X^0$ is the empty word). For integers $n \ge 2$, $K \ge 1$ and $1 \le c \le n - 1$,

$$G(n, K, c) = (c{+}1\,..\,n)\ (1..n)^K\ (n{-}1\,..\,1)\ (n..1)^{K-1}\ (n\,..\,c)$$

is the concatenation of these $2K + 2$ runs, a word over the letters $1, \dots, n$.

## Notes
In Lean, letters are natural numbers and words are lists. `Gupta.up a b` is the list $a, a+1, \dots, b$ (empty if $b < a$), `Gupta.down b a` is its reversal, and `Gupta.G n K c` is the concatenation above.
