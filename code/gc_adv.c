/* For a cyclic word built from runs: search for a permutation that the word does not cover.

   A run is a block i, i+1, ..., j (ascending) or j, j-1, ..., i (descending). The word is the cyclic
   concatenation of S runs R_0, ..., R_{S-1}.

   Criterion used. A permutation p, read cyclically, is covered by the word if and only if some cyclic shift
   x_1, ..., x_n of p can be cut into S consecutive pieces (some may be empty) such that, for some j, the
   i-th piece is a subsequence of the run R_{j+i-1}: monotone in the direction of that run, with all values in
   its range. (If p sits in the window that starts inside a run, move the pieces that use the beginning of that
   run to the front; coverage does not change under cyclic shifts of p.) For a given shift and j the pieces are
   found greedily: a letter goes into the current run if it fits, else the next run is tried.

   The search is simulated annealing over permutations. Its objective is the sum, over all shifts and all j, of
   max(0, S + 1 - runs needed); it is 0 exactly for an uncovered permutation. A permutation that is printed as
   uncovered must still be confirmed by the plain check (gc_verify.py or `gc_adv check`).

   Usage:
     gc_adv search n seed seconds run_1 ... run_S        runs written as 1..9 or 9..2
     gc_adv check  n p_1 ... p_n -- run_1 ... run_S      prints how many (shift, j) pairs embed p
     gc_adv screen n a b m steps seed                    every word of length m made of a ascending runs followed
                                                         by b descending runs (any ranges): one annealing of `steps`
                                                         proposals per word; prints the words for which no uncovered
                                                         permutation was found ("SURVIVOR", with the least objective
                                                         seen). GC_PART=i/k: share i of k (split after three runs).
*/
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAXN 64
#define MAXS 64

static int n, S;
static int lo[MAXS], hi[MAXS], up[MAXS];
static int p[MAXN];

/* number of runs needed to place x_r, x_{r+1}, ... (n letters, cyclically) starting with run j; capped */
static int runs_needed(int r, int j, int capv) {
    int used = 1, run = j, last = 0, have = 0;
    for (int t = 0; t < n; t++) {
        int x = p[(r + t) % n];
        for (;;) {
            if (x >= lo[run] && x <= hi[run] && (!have || (up[run] ? x > last : x < last))) { last = x; have = 1; break; }
            run = (run + 1) % S; used++; have = 0;
            if (used > capv) return used;
        }
    }
    return used;
}

static long energy(void) {
    long e = 0;
    for (int r = 0; r < n; r++)
        for (int j = 0; j < S; j++) {
            int u = runs_needed(r, j, S);
            if (u <= S) e += S + 1 - u;
        }
    return e;
}

static uint64_t st;
static inline uint64_t rnd(void) { st ^= st << 13; st ^= st >> 7; st ^= st << 17; return st; }
static inline double rnd01(void) { return (rnd() >> 11) * (1.0 / 9007199254740992.0); }


/* One annealing run from a random permutation. Returns the final objective (0: p is uncovered), or -1 if the
   time ran out. *best keeps the least objective seen. */
static long anneal_once(long steps, clock_t t0, double seconds, long *best, unsigned long long *evals) {
    for (int i = 0; i < n; i++) p[i] = i + 1;
    for (int i = n - 1; i > 0; i--) { int k = rnd() % (i + 1), t = p[i]; p[i] = p[k]; p[k] = t; }
    long e = energy();
    if (e < *best) *best = e;
    double T0 = 3.0, T1 = 0.15;
    double cool = pow(T1 / T0, 1.0 / steps), T = T0;
    for (long it = 0; it < steps && e > 0; it++, T *= cool) {
        int i = rnd() % n, k = rnd() % n;
        if (i == k) continue;
        int save[MAXN];
        memcpy(save, p, sizeof(int) * n);
        int kind = rnd() % 3;
        if (kind == 0) { int t = p[i]; p[i] = p[k]; p[k] = t; }                    /* swap two letters */
        else if (kind == 1) {                                                       /* move one letter */
            int x = p[i];
            if (i < k) memmove(p + i, p + i + 1, sizeof(int) * (k - i)); else memmove(p + k + 1, p + k, sizeof(int) * (i - k));
            p[k] = x;
        } else {                                                                    /* reverse a block */
            int a = i < k ? i : k, b = i < k ? k : i;
            while (a < b) { int t = p[a]; p[a] = p[b]; p[b] = t; a++; b--; }
        }
        long e2 = energy();
        (*evals)++;
        if (e2 <= e || rnd01() < exp(-(double)(e2 - e) / T)) e = e2; else memcpy(p, save, sizeof(int) * n);
        if (e < *best) *best = e;
        if (seconds > 0 && (it & 255) == 0 && (double)(clock() - t0) / CLOCKS_PER_SEC > seconds) return -1;
    }
    return e;
}

static int sc_a, sc_b, sc_m, sc_part = 0, sc_parts = 1;
static long sc_steps;
static unsigned long long sc_words, sc_surv, sc_nodes;

static void screen_rec(int i, int deficit) {
    if (i == 3 && (int)(sc_nodes++ % sc_parts) != sc_part) return;
    if (i == S) {
        if (deficit) return;
        sc_words++;
        long best = 1L << 60;
        unsigned long long ev = 0;
        long e = anneal_once(sc_steps, 0, 0, &best, &ev);
        if (e != 0) {
            sc_surv++;
            printf("SURVIVOR least_objective=%ld runs:", best);
            for (int r = 0; r < S; r++) printf(up[r] ? " %d..%d" : " %d..%d", up[r] ? lo[r] : hi[r], up[r] ? hi[r] : lo[r]);
            printf("\n");
            fflush(stdout);
        }
        return;
    }
    up[i] = i < sc_a;
    for (int d = 0; d <= deficit && d < n; d++)
        for (int l = 1; l <= d + 1; l++) { lo[i] = l; hi[i] = l + n - d - 1; screen_rec(i + 1, deficit - d); }
}

static int parse_runs(int argc, char **argv, int from) {
    S = 0;
    for (int i = from; i < argc; i++) {
        int a, b;
        if (sscanf(argv[i], "%d..%d", &a, &b) != 2 || a < 1 || b < 1 || a > n || b > n || S >= MAXS) return 0;
        up[S] = a <= b; lo[S] = a < b ? a : b; hi[S] = a < b ? b : a; S++;
    }
    return S > 0;
}

int main(int argc, char **argv) {
    if (argc < 4) { fprintf(stderr, "see the head of gc_adv.c\n"); return 2; }
    n = atoi(argv[2]);
    if (n < 2 || n > MAXN) { fprintf(stderr, "n out of range\n"); return 2; }
    if (!strcmp(argv[1], "check")) {
        for (int i = 0; i < n; i++) p[i] = atoi(argv[3 + i]);
        if (argc < 5 + n || strcmp(argv[3 + n], "--") || !parse_runs(argc, argv, 4 + n)) { fprintf(stderr, "bad arguments\n"); return 2; }
        int ok = 0;
        for (int r = 0; r < n; r++) for (int j = 0; j < S; j++) ok += runs_needed(r, j, S) <= S;
        printf("n = %d, %d runs: the permutation embeds for %d of %d pairs (shift, first run)%s\n", n, S, ok, n * S, ok ? "" : ": NOT COVERED");
        return ok ? 0 : 1;
    }
    if (!strcmp(argv[1], "screen")) {
        if (argc != 8) { fprintf(stderr, "screen n a b m steps seed\n"); return 2; }
        sc_a = atoi(argv[3]); sc_b = atoi(argv[4]); sc_m = atoi(argv[5]); sc_steps = atol(argv[6]);
        S = sc_a + sc_b;
        int deficit = S * n - sc_m;
        if (S < 1 || S > MAXS || deficit < 0) { fprintf(stderr, "bad a, b or m\n"); return 2; }
        if (getenv("GC_PART")) sscanf(getenv("GC_PART"), "%d/%d", &sc_part, &sc_parts);
        st = 0x9E3779B97F4A7C15ULL ^ (uint64_t)(atol(argv[7]) * 2654435761u + 977);
        for (int i = 0; i < 20; i++) rnd();
        screen_rec(0, deficit);
        printf("DONE screen n=%d a=%d b=%d m=%d steps=%ld part %d of %d: words=%llu survivors=%llu\n", n, sc_a, sc_b, sc_m, sc_steps, sc_part, sc_parts, sc_words, sc_surv);
        return 0;
    }
    if (strcmp(argv[1], "search") || argc < 6) { fprintf(stderr, "search n seed seconds runs...\n"); return 2; }
    long seed = atol(argv[3]);
    double seconds = atof(argv[4]);
    if (!parse_runs(argc, argv, 5)) { fprintf(stderr, "bad runs\n"); return 2; }
    st = 0x9E3779B97F4A7C15ULL ^ (uint64_t)(seed * 2654435761u + 977);
    for (int i = 0; i < 20; i++) rnd();
    clock_t t0 = clock();
    long best = 1L << 60;
    unsigned long long evals = 0;
    for (;;) {
        long e = anneal_once(400000, t0, seconds, &best, &evals);
        if (e < 0) goto out;
        if (e == 0) {
            printf("UNCOVERED n=%d cpu_s=%.1f evals=%llu perm:", n, (double)(clock() - t0) / CLOCKS_PER_SEC, evals);
            for (int i = 0; i < n; i++) printf(" %d", p[i]);
            printf("\n");
            return 0;
        }
    }
out:
    printf("NONE n=%d cpu_s=%.1f evals=%llu least_objective=%ld\n", n, (double)(clock() - t0) / CLOCKS_PER_SEC, evals, best);
    return 1;
}
