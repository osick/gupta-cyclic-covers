---
kind: computation
title: "Test of the cut used in the proof of the cover theorem"
uses: [cover-lemma]
check: python3 code/gc_proof_check.py
expect: "RESULT: the proof's cut is valid for n = 5 (length 12): all 24, n = 6 (length 18): all 120, n = 7 (length 24): all 720, n = 9 (length 40): all 40320, n = 10 (length 50): all 362880, n = 11 (length 60): all 3628800 permutations with first letter 1, and for 200000 random permutations for each n from 13 to 43 that is not a multiple of 4"
timeout: 3600
bounds: "the words G(n, K, c) with K = floor(n/4) and c = (K+1) n - floor(n^2/4). n = 5, 6, 7, 9, 10, 11: every permutation with first letter 1 (the cut does not depend on where the cyclic reading starts); n = 13, ..., 43 except multiples of 4: 200 000 random permutations each, three quarters of them built from short blocks so that the number of descents is near n/2. Python, standard library, no code shared with the C programs."
---

For the permutations named in the bounds, the program builds the index $i$ and the cut exactly as the proof of [[cover-lemma]] describes them, and then checks without reference to the proof that the pieces are a cyclic shift of the permutation, that each piece fits its run, and that the shift is a subsequence of the word. No failure.

## Notes
A test of the proof's steps, not a proof. It would catch a wrong count or a wrong range in the proof for the tested $n$.
