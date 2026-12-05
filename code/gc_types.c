/* Exact check of a cyclic word built from runs, by "types" of permutations instead of permutations.

   A run is a block a, a+1, ..., b (ascending) or b, b-1, ..., a (descending). The word is the cyclic
   concatenation of S runs.

   Classes. Cut the values 1..n at every lower end a and after every upper end b of a run. The pieces are the
   classes: two values of one class lie in exactly the same runs.

   Type of a permutation x_0, ..., x_{n-1} (read cyclically): the class of every x_i, and for every i whether
   x_i < x_{i+1} (indices modulo n).

   Why the type decides coverage. By the chunk criterion (head of gc_adv.c) the word covers the permutation if
   and only if some cyclic shift of it can be cut into S consecutive pieces, the i-th a subsequence of the run
   R_{j+i-1}. A piece is a subsequence of a run exactly if it is monotone in the run's direction and its values
   lie in the run's range. Both depend only on the type. The pieces are found greedily, as in gc_adv.c.

   Which types occur. A type is given by a sequence of classes in which class c occurs as often as it has values,
   and a choice of "<" or ">" for every pair of neighbours. Between different classes the choice is forced.
   Inside a class it is free, and every choice occurs: the positions of a class form stretches of neighbours,
   every pattern of rises and falls on a stretch is realised by some arrangement of distinct numbers, and
   different stretches can be given disjoint sets of values of the class. (If there is only one class, the two
   patterns "all rising" and "all falling" around the whole cycle do not occur and are left out.)

   Coverage is the same for all cyclic shifts of a permutation, so if some class has a single value, only the
   types with that value at position 0 are listed.

   Usage:
     gc_types check n run_1 ... run_S      runs written as 1..9 or 9..2
   prints the number of types, the number of uncovered types and, for the first few uncovered types, a
   permutation of that type (GC_SHOW=number, default 3). Exit code 0: cover, 1: not a cover.
     GC_PART=i/k   only share i (0-based) of k of the class sequences
     GC_DUMP=1     print every type: class sequence, pattern (u: x_i < x_{i+1}), 1 if covered

     gc_types screen n dirs m              every word of length m whose runs have the directions given by dirs
                                           (a string of u and d, one letter per run; any ranges)
   prints "COVER run_1 ... run_S" for every such word that is a cover, and a count at the end. Each word is
   first tried against a growing list of permutations that earlier words did not cover (plain greedy test on
   the values, as in gc_adv.c). A word that covers all of them is checked exactly by types; if a type is
   uncovered, a permutation of that type joins the list. So every word is decided exactly.
   The search chooses the runs one after the other and leaves a branch as soon as the list rules it out
   (see screen_rec).
     GC_PART=i/k   only share i (0-based) of k of the words (split by the first two runs)
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAXN 30
#define MAXS 64

static int n, S;
static int lo[MAXS], hi[MAXS], up[MAXS];
static int ncl, cls_lo[MAXN + 2], cls_sz[MAXN + 2];
static unsigned inr[MAXS];          /* bit c: class c lies in the range of the run */
static int cl[MAXN], asc[MAXN];     /* asc[i] = 1 if x_i < x_{i+1 mod n} */
static int rem_[MAXN + 2];
static int part = 0, parts = 1, show = 3, dump = 0;
static unsigned long long seqs, types, bad;
static int last_r, last_j;
static int stop_first = 0, stopped = 0;   /* screen: stop the exact check at the first uncovered type */
static int witness[MAXN];

/* can the shift that starts at position r be cut into at most S pieces, the first in run j? */
static int embeds(int r, int j) {
    int used = 1, run = j, have = 0, prev_asc = 0;
    int i = r;
    for (int t = 0; t < n; t++) {
        int c = cl[i];
        for (;;) {
            if ((inr[run] >> c & 1) && (!have || prev_asc == up[run])) { have = 1; break; }
            if (++run == S) run = 0;
            have = 0;
            if (++used > S) return 0;
        }
        prev_asc = asc[i];
        if (++i == n) i = 0;
    }
    return 1;
}

static int covered(void) {
    if (embeds(last_r, last_j)) return 1;
    for (int r = 0; r < n; r++)
        for (int j = 0; j < S; j++)
            if ((inr[j] >> cl[r] & 1) && embeds(r, j)) { last_r = r; last_j = j; return 1; }
    return 0;
}

/* a permutation with the current type */
static void realise(int *x) {
    int next[MAXN + 2];
    for (int c = 0; c < ncl; c++) next[c] = cls_lo[c];
    int start = 0;                                   /* a position whose left neighbour has another class */
    if (ncl > 1) while (cl[start] == cl[(start + n - 1) % n]) start++;
    else while (asc[(start + n - 1) % n] || !asc[start]) start++;   /* one class: start at a local minimum, which gets the least value */
    int t = 0;
    while (t < n) {
        int len = 1;
        while (t + len < n && cl[(start + t + len) % n] == cl[(start + t) % n]) len++;
        int rank[MAXN];
        for (int q = 0; q < len; q++) rank[q] = q;
        for (int q = 0; q < len - 1;) {              /* reverse every maximal falling stretch */
            if (asc[(start + t + q) % n]) { q++; continue; }
            int e = q;
            while (e < len - 1 && !asc[(start + t + e) % n]) e++;
            for (int a = q, b = e; a < b; a++, b--) { int s = rank[a]; rank[a] = rank[b]; rank[b] = s; }
            q = e;
        }
        int c = cl[(start + t) % n];
        for (int q = 0; q < len; q++) x[(start + t + q) % n] = next[c] + rank[q];
        next[c] += len;
        t += len;
    }
}

static void one_sequence(void) {
    int freepos[MAXN], nf = 0;
    for (int i = 0; i < n; i++) {
        int k = (i + 1) % n;
        if (cl[i] == cl[k]) freepos[nf++] = i; else asc[i] = cl[i] < cl[k];
    }
    for (unsigned long long mask = 0; mask < (1ULL << nf); mask++) {
        for (int f = 0; f < nf; f++) asc[freepos[f]] = (int)(mask >> f & 1);
        if (ncl == 1 && (mask == 0 || mask == (1ULL << nf) - 1)) continue;
        types++;
        int ok = covered();
        if (dump) {
            printf("T ");
            for (int i = 0; i < n; i++) printf("%d%s", cl[i], i + 1 < n ? "." : " ");
            for (int i = 0; i < n; i++) putchar(asc[i] ? 'u' : 'd');
            printf(" %d\n", ok);
        }
        if (!ok) {
            bad++;
            if (stop_first) { realise(witness); stopped = 1; return; }
            if ((int)bad <= show) {
                int x[MAXN];
                realise(x);
                printf("UNCOVERED");
                for (int i = 0; i < n; i++) printf(" %d", x[i]);
                printf("\n");
                fflush(stdout);
            }
        }
    }
}

static void sequences(int i) {
    if (stopped) return;
    if (i == n) {
        if ((int)(seqs++ % (unsigned long long)parts) == part) one_sequence();
        return;
    }
    for (int c = 0; c < ncl; c++)
        if (rem_[c] > 0) { rem_[c]--; cl[i] = c; sequences(i + 1); rem_[c]++; }
}

static int cmp_int(const void *a, const void *b) { return *(const int *)a - *(const int *)b; }

/* classes of the current runs */
static void make_classes(void) {
    int cut[2 * MAXS + 2], nc = 0;
    cut[nc++] = 1; cut[nc++] = n + 1;
    for (int r = 0; r < S; r++) { cut[nc++] = lo[r]; cut[nc++] = hi[r] + 1; }
    qsort(cut, nc, sizeof(int), cmp_int);
    ncl = 0;
    for (int i = 0; i + 1 < nc; i++)
        if (cut[i] < cut[i + 1]) { cls_lo[ncl] = cut[i]; cls_sz[ncl] = cut[i + 1] - cut[i]; ncl++; }
    for (int r = 0; r < S; r++) {
        inr[r] = 0;
        for (int c = 0; c < ncl; c++)
            if (cls_lo[c] >= lo[r] && cls_lo[c] + cls_sz[c] - 1 <= hi[r]) inr[r] |= 1u << c;
    }
}

/* go through all types of the current runs; counts in seqs, types, bad */
static void all_types(void) {
    make_classes();
    seqs = types = bad = 0;
    stopped = 0;
    last_r = last_j = 0;
    for (int c = 0; c < ncl; c++) rem_[c] = cls_sz[c];
    int single = -1;
    for (int c = 0; c < ncl && single < 0; c++) if (cls_sz[c] == 1 && ncl > 1) single = c;
    if (single >= 0) { cl[0] = single; rem_[single] = 0; sequences(1); } else sequences(0);
}

/* ---- screen ---- */
#define POOLMAX 200000
static int (*pool)[MAXN];
static int npool;
static unsigned long long sc_words, sc_covers, sc_exact, sc_cut;
static int sc_part = 0, sc_parts = 1;

/* plain greedy test on the values: is the permutation x covered by the current runs? */
static int perm_covered(const int *x) {
    for (int r = 0; r < n; r++)
        for (int j = 0; j < S; j++) {
            int used = 1, run = j, have = 0, last = 0, i = r, ok = 1;
            for (int t = 0; t < n && ok; t++) {
                int v = x[i];
                for (;;) {
                    if (v >= lo[run] && v <= hi[run] && (!have || (up[run] ? v > last : v < last))) { last = v; have = 1; break; }
                    if (++run == S) run = 0;
                    have = 0;
                    if (++used > S) { ok = 0; break; }
                }
                if (++i == n) i = 0;
            }
            if (ok) return 1;
        }
    return 0;
}

/* is every permutation of the list covered by the current runs? If not, the one that is not moves forward. */
static int list_covered(void) {
    for (int q = 0; q < npool; q++)
        if (!perm_covered(pool[q])) {
            if (q > 0) {
                int tmp[MAXN];
                memcpy(tmp, pool[q], sizeof tmp); memcpy(pool[q], pool[q - 1], sizeof tmp); memcpy(pool[q - 1], tmp, sizeof tmp);
            }
            return 0;
        }
    return 1;
}

static void screen_word(void) {
    sc_words++;
    if (!list_covered()) return;
    sc_exact++;
    all_types();
    if (stopped) {
        if (perm_covered(witness)) { fprintf(stderr, "internal error: the two tests disagree\n"); exit(3); }
        if (npool < POOLMAX) memcpy(pool[npool++], witness, sizeof witness);
        return;
    }
    sc_covers++;
    printf("COVER");
    for (int r = 0; r < S; r++) printf(" %d..%d", up[r] ? lo[r] : hi[r], up[r] ? hi[r] : lo[r]);
    printf("\n");
    fflush(stdout);
}

/* Runs 0..i-1 are chosen. Shortening a run never adds covered permutations, so if the word with the runs
   i..S-1 taken in full (1..n) leaves a permutation of the list uncovered, no choice of the remaining runs
   gives a cover, and the branch is left. */
static void screen_rec(int i, int deficit, unsigned key) {
    if (i == S) { if (deficit == 0) screen_word(); return; }
    if (i == 2 && (int)(key % (unsigned)sc_parts) != sc_part) return;
    if (deficit > (S - i) * (n - 1)) return;
    for (int d = 0; d <= deficit && d < n; d++)
        for (int l = 1; l <= d + 1; l++) {
            lo[i] = l; hi[i] = l + n - d - 1;
            if (d > 0 && i + 1 < S) {
                for (int r = i + 1; r < S; r++) { lo[r] = 1; hi[r] = n; }
                if (!list_covered()) { sc_cut++; continue; }
            }
            screen_rec(i + 1, deficit - d, key * 1000003u + (unsigned)(d * 64 + l));
        }
}

int main(int argc, char **argv) {
    if (argc < 4 || (strcmp(argv[1], "check") && strcmp(argv[1], "screen"))) { fprintf(stderr, "gc_types check n runs... | gc_types screen n dirs m\n"); return 2; }
    n = atoi(argv[2]);
    if (n < 2 || n > MAXN) { fprintf(stderr, "n out of range\n"); return 2; }
    if (getenv("GC_PART") && (sscanf(getenv("GC_PART"), "%d/%d", &part, &parts) != 2 || parts < 1 || part < 0 || part >= parts)) { fprintf(stderr, "bad GC_PART\n"); return 2; }
    if (!strcmp(argv[1], "screen")) {
        if (argc != 5) { fprintf(stderr, "gc_types screen n dirs m\n"); return 2; }
        S = (int)strlen(argv[3]);
        int m = atoi(argv[4]);
        if (S < 1 || S > MAXS || S * n < m || m < S) { fprintf(stderr, "bad dirs or m\n"); return 2; }
        for (int r = 0; r < S; r++) {
            if (argv[3][r] != 'u' && argv[3][r] != 'd') { fprintf(stderr, "dirs: only u and d\n"); return 2; }
            up[r] = argv[3][r] == 'u';
        }
        sc_part = part; sc_parts = parts; part = 0; parts = 1;
        stop_first = 1;
        pool = malloc(sizeof(*pool) * POOLMAX);
        if (!pool) return 2;
        screen_rec(0, S * n - m, 0);
        printf("DONE screen n=%d dirs=%s m=%d part %d of %d: words reached=%llu branches left=%llu exact checks=%llu list=%d covers=%llu\n",
               n, argv[3], m, sc_part, sc_parts, sc_words, sc_cut, sc_exact, npool, sc_covers);
        return 0;
    }
    for (int i = 3; i < argc; i++) {
        int a, b;
        if (sscanf(argv[i], "%d..%d", &a, &b) != 2 || a < 1 || b < 1 || a > n || b > n || S >= MAXS) { fprintf(stderr, "bad run %s\n", argv[i]); return 2; }
        up[S] = a <= b; lo[S] = a < b ? a : b; hi[S] = a < b ? b : a;
        S++;
    }
    if (getenv("GC_SHOW")) show = atoi(getenv("GC_SHOW"));
    dump = getenv("GC_DUMP") != NULL;
    all_types();
    printf("n = %d, %d runs, %d classes (sizes", n, S, ncl);
    for (int c = 0; c < ncl; c++) printf(" %d", cls_sz[c]);
    printf("), part %d of %d: class sequences=%llu types=%llu uncovered types=%llu\n", part, parts, seqs, types, bad);
    return bad ? 1 : 0;
}
