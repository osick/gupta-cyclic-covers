# Gupta's second conjecture: cyclic words read in both directions

A cyclic word over 1..n is a *two-direction cover* if for every permutation p of 1..n the word covers p or the
reverse of p. Let b(n) be the least length. H. Gupta (1981) conjectured b(n) = floor((3n^2 + 4)/8), that is
2, 3, 6, 9, 14, 18 for n = 2..7, and verified it up to n = 6. Z. Hunter (Combinatorial Theory 3(2), 2023,
Section 5.3) showed that the formula fails for all large n.

**Result of 7 December 2026:** b(3), ..., b(7) = 3, 6, 9, 14, 19. The formula fails first at n = 7.

This is a computation by an AI agent, done in about two hours. It is not a statement of the blueprint and no
referee has read the programs.

## Programs

| File | What it does |
|---|---|
| `brute.c` | Plain search: all words with first letter 1 and no equal neighbours; `brute n mode Lmax` (mode 2 = both directions), `brute n mode 0 WORD` tests one word. |
| `plain.c` | Tests one word against all n! permutations by the definition. |
| `bx2.c` | Direct search over words in first-occurrence order of the letters, in parts: `bx2 n L 2 part parts`. Its test is described at the top of the file. |
| `bx.c` | A second direct search, and the insertion method: a cover on n letters with one letter deleted is a cover on n - 1 letters, so all covers of length L come from shorter covers on n - 1 letters. |

Compile with `gcc -O2 -o NAME NAME.c`.

## Records (`code/runs/two-directions/`)

| File | What it shows |
|---|---|
| `01-enum-small.txt` | `bx` reproduces b(3), b(4), b(5) = 3, 6, 9 and the known values 2, 4, 8, 12 for one direction. |
| `02-enum-6-13.txt`, `04-canon-6-14.txt`, `covers-6-14.txt` | n = 6: no cover of length 13; the 18 classes of covers of length 14. |
| `07-enum-7-17.SUMMARY.txt`, `06-ext-7-17.txt` | n = 7: no cover of length 17, by direct search and by insertion. |
| `direct-7-18/`, `11-ext-7-18.txt` | n = 7: no cover of length 18, by direct search (`bx2`, 24 parts) and by insertion. |
| `rerun-7-18/` | The direct search for length 18 run a second time from the files in this folder. |
| `direct-7-19/`, `12-ext-7-19-k45.txt`, `17-ext-7-19-k3.txt`, `covers-7-19.txt` | n = 7: the 27 classes of covers of length 19, the same by both methods. |

A cover of length 19 for n = 7 is 1 2 3 4 5 6 7 2 3 4 5 6 7 2 3 4 5 6 7, which is Gupta's own general
construction. Classes are taken under renaming of the letters, rotation and reversal.

Not included: a value for n = 8 (26, by the insertion method only) and bounds for n = 9, which are less well
checked.
