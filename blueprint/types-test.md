---
kind: computation
title: "Test of the type-based program against the plain check"
uses: [run-word-criterion]
check: python3 code/gc_types_table.py test
expect: "RESULT: 605 words, 170652 types, C program and plain check agree on every type (97 covers, 508 words with uncovered types)"
bounds: "605 run-words with n between 5 and 8 (5 fixed, 600 random with seed 7). For each word every permutation with the chosen first letter is checked against every rotation by code/gc_verify.py; the types are computed in Python, independently of the C program."
---

For 605 run-words with $5 \le n \le 8$ the program `code/gc_types.c` lists exactly the types ([[run-word-criterion]]) that occur among the permutations, permutations of one type are all covered or all uncovered, the program's answer for every type is the answer of the plain check, and every permutation it prints as uncovered is uncovered.

## Notes
This tests the program and, for these words, the statements (c) and (d) of [[run-word-criterion]]. It does not replace their proof.
