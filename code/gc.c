/* Cyclic words that contain every permutation (Gupta's problem, Guy E22).

   A cyclic word w of length m over the letters 0..n-1 "covers" a permutation p of the letters if some
   rotation of w, read as a linear word of length m, contains p as a subsequence. The word is a cover if
   it covers all n! permutations.

   Counting. Let p start with the letter a. If p is a subsequence of the rotation that starts at position
   j, it is also one of the rotation that starts at the first occurrence q >= j of a (the window moves
   right, the greedy embedding does not). So only the rotations starting at an occurrence of the first
   letter matter. The count walks the tree of prefixes of permutations and carries, for every such start
   q, the position reached by the greedy embedding; a start dies when the embedding leaves its window
   [q, q+m). A prefix with no living start has no covered extension.

   Usage:
     gc count  n  w_1 ... w_m              letters 1..n; prints the number of uncovered permutations
     gc anneal n m seed seconds [s k_1 ... k_n]
                                           simulated annealing for a cover of length m. With s and a
                                           letter permutation k (k_i = image of letter i): only words
                                           with w[i+s] = k(w[i]) are searched; s must divide m.
                                           The environment variables GC_T0 (start temperature) and
                                           GC_STEPS (proposals per restart) replace the defaults.
     gc all    n m s k_1 ... k_n           every word with w[i+s] = k(w[i]) and w[0] = 1: prints the
                                           covers and the smallest number of uncovered permutations.
                                           GC_SHOW: how many covers to print (default 20). GC_DISTINCT:
                                           only words whose first s letters are pairwise different.
     gc runs n m S                         every word of length m that is a concatenation of at most S
                                           runs; a run is i, i+1, ..., j or j, j-1, ..., i. Prints the
                                           covers (at most GC_SHOW) and the least number of uncovered
                                           permutations. The first run is ascending and starts the word.
                                           GC_PART=i/k: only share i (0-based) of k, split after two runs.
                                           GC_COVERS_ONLY=1: only decide cover or not (much faster).
     GC_FIRST=1 (any command): count only the permutations that begin with 1, times n; exact, see below.
     gc exhaust n m [part parts]           every word of length m in which all n letters occur and whose
                                           letters first occur in the order 1, 2, ..., n (every word is
                                           such a word after renaming its letters). Prints the covers.
                                           With part and parts: only the share number part (0-based)
                                           of the words, split at the seventh letter.
*/
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAXN 16
#define MAXM 128

static int n, m;
static int w[MAXM];
static int nx[2 * MAXM + 2][MAXN];
static uint64_t fact[MAXN + 1];
static uint64_t acc, cap = UINT64_MAX;   /* running count of uncovered permutations; counting stops above cap */

static void build(void) {
    int L = 2 * m;
    for (int a = 0; a < n; a++) nx[L][a] = L;
    for (int pos = L - 1; pos >= 0; pos--) {
        memcpy(nx[pos], nx[pos + 1], sizeof(int) * n);
        nx[pos][w[pos % m]] = pos;
    }
}

/* k letters are placed; cur[i] is the next free position of living start i, lim[i] the end of its window.
   The starts are in increasing order, so lim is increasing. Returns the number of uncovered permutations
   that extend the prefix. */
static void dfs(int k, unsigned used, int cnt, const int *cur, const int *lim) {
    int c2[MAXM], l2[MAXM];
    for (int b = 0; b < n; b++) {
        if (used >> b & 1) continue;
        int c = 0, best = 1 << 30;
        /* from the last start to the first: a start is kept only if it is strictly ahead of every later
           start (a later start has a later window end, so it is at least as good otherwise) */
        for (int i = cnt - 1; i >= 0; i--) {
            int t = nx[cur[i]][b];
            if (t < lim[i] && t + 1 < best) {
                best = t + 1;
                c2[c] = t + 1;
                l2[c] = lim[i];
                c++;
            }
        }
        if (c == 0) {
            acc += fact[n - k - 1];
            if (acc > cap) return;
        } else if (k + 1 < n) {
            /* c2, l2 are in decreasing order of start; dfs wants increasing order */
            for (int i = 0; i < c / 2; i++) {
                int t = c2[i]; c2[i] = c2[c - 1 - i]; c2[c - 1 - i] = t;
                t = l2[i]; l2[i] = l2[c - 1 - i]; l2[c - 1 - i] = t;
            }
            dfs(k + 1, used | 1u << b, c, c2, l2);
            if (acc > cap) return;
        }
    }
}

/* The number of uncovered permutations; if it exceeds cap, some number above cap. */
/* If first_only is set, only permutations that begin with the letter 1 are counted and the count is multiplied
   by n. This is exact: if p_1, ..., p_n sits at positions i_1 < ... < i_n of a rotation, then
   i_2 < ... < i_n < i_1 + m lie in the window of length m that starts at i_2, so p_2, ..., p_n, p_1 is covered
   as well. Coverage is therefore the same for all n cyclic shifts of a permutation, and exactly one of them
   begins with 1. */
static int first_only = 0;

static uint64_t uncovered(void) {
    build();
    acc = 0;
    uint64_t outer = cap;
    if (first_only && cap != UINT64_MAX) cap = cap / n;
    int cur[MAXM], lim[MAXM];
    for (int a = 0; a < (first_only ? 1 : n) && acc <= cap; a++) {
        int cnt = 0;
        for (int q = 0; q < m; q++)
            if (w[q] == a) { cur[cnt] = q + 1; lim[cnt] = q + m; cnt++; }
        if (cnt == 0) acc += fact[n - 1];
        else if (n > 1) dfs(1, 1u << a, cnt, cur, lim);
    }
    cap = outer;
    return first_only ? acc * n : acc;
}

static uint64_t rng_state;
static inline uint64_t rnd(void) {
    rng_state ^= rng_state << 13; rng_state ^= rng_state >> 7; rng_state ^= rng_state << 17;
    return rng_state;
}
static inline double rnd01(void) { return (rnd() >> 11) * (1.0 / 9007199254740992.0); }

static int s_len, sigma[MAXN], base[MAXM];

static void expand(void) {
    for (int i = 0; i < s_len; i++) {
        int a = base[i];
        for (int j = i; j < m; j += s_len) { w[j] = a; a = sigma[a]; }
    }
}

static int sigma_ok(void) {
    /* sigma^(m/s) must be the identity */
    for (int a = 0; a < n; a++) {
        int b = a;
        for (int t = 0; t < m / s_len; t++) b = sigma[b];
        if (b != a) return 0;
    }
    return 1;
}

static unsigned long long ru_words, ru_covers, ru_nodes;
static int ru_part = 0, ru_parts = 1;
static uint64_t ru_best;
static long ru_show;
static int ru_desc[64][3], ru_cnt;   /* the runs of the current word: first letter, last letter, length */
static void print_word(void);

static void runs_rec(int pos, int left) {
    if (pos == m) {
        cap = ru_best;
        uint64_t e = uncovered();
        cap = UINT64_MAX;
        ru_words++;
        if (e < ru_best) ru_best = e;
        if (e == 0) {
            ru_covers++;
            if ((long)ru_covers <= ru_show) {
                printf("COVER n=%d m=%d runs:", n, m);
                for (int i = 0; i < ru_cnt; i++) printf(" %d..%d", ru_desc[i][0] + 1, ru_desc[i][1] + 1);
                printf("\n");
                fflush(stdout);
            }
        }
        return;
    }
    if (left == 0 || (m - pos) > left * n) return;
    if (ru_cnt == 2 && (int)(ru_nodes++ % ru_parts) != ru_part) return;   /* split after the second run */
    for (int len = 1; len <= n && len <= m - pos; len++)
        for (int a = 0; a + len <= n; a++)
            for (int dir = 0; dir < 2; dir++) {
                if (len == 1 && dir == 1) continue;       /* a single letter is the same in both directions */
                if (pos == 0 && dir == 1) continue;       /* reversing all letters (x -> n+1-x) swaps the directions */
                for (int i = 0; i < len; i++) w[pos + i] = dir ? a + len - 1 - i : a + i;
                ru_desc[ru_cnt][0] = w[pos]; ru_desc[ru_cnt][1] = w[pos + len - 1]; ru_desc[ru_cnt][2] = len;
                ru_cnt++;
                runs_rec(pos + len, left - 1);
                ru_cnt--;
            }
}

static unsigned long long ex_words, ex_covers, ex_nodes;
static int ex_part = 0, ex_parts = 1;

/* positions 0..pos-1 are set and use the letters 0..used-1, first occurrences in increasing order */
static void exhaust(int pos, int used) {
    if (n - used > m - pos) return;          /* not enough room left for the missing letters */
    if (pos == 6 || (pos == m && m < 6)) { if ((int)(ex_nodes++ % ex_parts) != ex_part) return; }
    if (pos == m) {
        cap = 0;
        uint64_t e = uncovered();
        cap = UINT64_MAX;
        ex_words++;
        if (e == 0) { ex_covers++; printf("COVER n=%d m=%d word:", n, m); print_word(); printf("\n"); fflush(stdout); }
        return;
    }
    for (int a = 0; a <= used && a < n; a++) {
        w[pos] = a;
        exhaust(pos + 1, a == used ? used + 1 : used);
    }
}

static void print_word(void) {
    for (int i = 0; i < m; i++) printf(" %d", w[i] + 1);
}

int main(int argc, char **argv) {
    fact[0] = 1;
    for (int i = 1; i <= MAXN; i++) fact[i] = fact[i - 1] * i;
    if (argc < 3) { fprintf(stderr, "see the head of gc.c\n"); return 2; }
    n = atoi(argv[2]);
    if (n < 1 || n > MAXN) { fprintf(stderr, "n out of range\n"); return 2; }
    first_only = getenv("GC_FIRST") != NULL;   /* count only permutations beginning with 1 (see uncovered) */

    if (!strcmp(argv[1], "count")) {
        m = argc - 3;
        if (m < 1 || m > MAXM) { fprintf(stderr, "word length out of range\n"); return 2; }
        for (int i = 0; i < m; i++) {
            w[i] = atoi(argv[3 + i]) - 1;
            if (w[i] < 0 || w[i] >= n) { fprintf(stderr, "letter out of range\n"); return 2; }
        }
        printf("n = %d, length %d, uncovered permutations: %llu of %llu\n", n, m,
               (unsigned long long)uncovered(), (unsigned long long)fact[n]);
        return 0;
    }

    if (!strcmp(argv[1], "anneal")) {
        if (argc < 6) { fprintf(stderr, "anneal n m seed seconds [s k_1..k_n]\n"); return 2; }
        m = atoi(argv[3]);
        long seed = atol(argv[4]);
        double seconds = atof(argv[5]);
        s_len = m;
        for (int a = 0; a < n; a++) sigma[a] = a;
        if (argc >= 7) {
            s_len = atoi(argv[6]);
            if (argc != 7 + n) { fprintf(stderr, "need n images after s\n"); return 2; }
            for (int a = 0; a < n; a++) sigma[a] = atoi(argv[7 + a]) - 1;
        }
        if (m < 1 || m > MAXM || s_len < 1 || m % s_len || !sigma_ok()) { fprintf(stderr, "bad m, s or k\n"); return 2; }
        rng_state = 0x9E3779B97F4A7C15ULL ^ (uint64_t)(seed * 2654435761u + 12345);
        for (int i = 0; i < 20; i++) rnd();
        clock_t t0 = clock();
        unsigned long long evals = 0, restarts = 0;
        uint64_t best_ever = fact[n];
        for (;;) {
            restarts++;
            for (int i = 0; i < s_len; i++) base[i] = rnd() % n;
            expand();
            uint64_t e = uncovered();
            evals++;
            /* temperature from T0 down to T1 over `steps` proposals */
            double T0 = getenv("GC_T0") ? atof(getenv("GC_T0")) : 0.02 * (double)fact[n] / n, T1 = 0.3;
            long steps = getenv("GC_STEPS") ? atol(getenv("GC_STEPS")) : 200000L + 20000L * s_len;
            double cool = pow(T1 / T0, 1.0 / steps), T = T0;
            for (long it = 0; it < steps && e > 0; it++, T *= cool) {
                int i = rnd() % s_len, j = rnd() % s_len, oi = base[i], oj = base[j];
                if (rnd() % 4 == 0 && s_len > 1) { base[i] = oj; base[j] = oi; if (oi == oj) continue; }
                else { int a = rnd() % (n - 1); if (a >= oi) a++; base[i] = a; }
                expand();
                cap = e + (uint64_t)(30.0 * T) + 1;
                uint64_t e2 = uncovered();
                cap = UINT64_MAX;
                evals++;
                if (e2 <= e || rnd01() < exp(-((double)e2 - (double)e) / T)) e = e2;
                else { base[i] = oi; base[j] = oj; }
                if (e < best_ever) best_ever = e;
                if ((it & 1023) == 0 && (double)(clock() - t0) / CLOCKS_PER_SEC > seconds) goto out;
            }
            if (e == 0) {
                expand();
                double sec = (double)(clock() - t0) / CLOCKS_PER_SEC;
                printf("FOUND n=%d m=%d s=%d seed=%ld cpu_s=%.1f evals=%llu restarts=%llu word:", n, m, s_len, seed, sec, evals, restarts);
                print_word();
                printf("\n");
                return 0;
            }
        }
    out:
        printf("NONE n=%d m=%d s=%d seed=%ld cpu_s=%.1f evals=%llu restarts=%llu best_uncovered=%llu\n", n, m, s_len, seed,
               (double)(clock() - t0) / CLOCKS_PER_SEC, evals, restarts, (unsigned long long)best_ever);
        return 1;
    }

    if (!strcmp(argv[1], "all")) {
        if (argc != 5 + n) { fprintf(stderr, "all n m s k_1..k_n\n"); return 2; }
        m = atoi(argv[3]);
        s_len = atoi(argv[4]);
        for (int a = 0; a < n; a++) sigma[a] = atoi(argv[5 + a]) - 1;
        if (m < 1 || m > MAXM || s_len < 1 || m % s_len || !sigma_ok()) { fprintf(stderr, "bad m, s or k\n"); return 2; }
        uint64_t best = fact[n];
        unsigned long long words = 0, covers = 0;
        long show = getenv("GC_SHOW") ? atol(getenv("GC_SHOW")) : 20;
        int distinct = getenv("GC_DISTINCT") != NULL;   /* only base words with pairwise different letters */
        memset(base, 0, sizeof base);
        for (;;) {
            int ok = 1;
            if (distinct) {
                unsigned seen = 0;
                for (int i = 0; i < s_len && ok; i++) { if (seen >> base[i] & 1) ok = 0; seen |= 1u << base[i]; }
            }
            if (ok) {
                expand();
                cap = best;
                uint64_t e = uncovered();
                cap = UINT64_MAX;
                words++;
                if (e < best) best = e;
                if (e == 0) {
                    covers++;
                    if ((long)covers <= show) { printf("COVER n=%d m=%d s=%d word:", n, m, s_len); print_word(); printf("\n"); fflush(stdout); }
                }
            }
            int i = s_len - 1;
            while (i >= 1 && base[i] == n - 1) base[i--] = 0;   /* base[0] stays 0 */
            if (i < 1) break;
            base[i]++;
        }
        printf("DONE n=%d m=%d s=%d words=%llu covers=%llu best_uncovered=%llu\n", n, m, s_len, words, covers, (unsigned long long)best);
        return 0;
    }
    if (!strcmp(argv[1], "runs")) {
        if (argc != 5) { fprintf(stderr, "runs n m S\n"); return 2; }
        m = atoi(argv[3]);
        int S = atoi(argv[4]);
        if (m < 1 || m > MAXM || S < 1 || S > 60) { fprintf(stderr, "bad m or S\n"); return 2; }
        ru_best = getenv("GC_COVERS_ONLY") ? 0 : fact[n];   /* 0: stop counting a word at its first uncovered permutation */
        ru_show = getenv("GC_SHOW") ? atol(getenv("GC_SHOW")) : 20;
        if (getenv("GC_PART")) sscanf(getenv("GC_PART"), "%d/%d", &ru_part, &ru_parts);
        if (ru_parts < 1 || ru_part < 0 || ru_part >= ru_parts) { fprintf(stderr, "bad GC_PART\n"); return 2; }
        runs_rec(0, S);
        printf("DONE runs n=%d m=%d S=%d: words=%llu covers=%llu best_uncovered=%llu\n", n, m, S, ru_words, ru_covers, (unsigned long long)ru_best);
        return 0;
    }
    if (!strcmp(argv[1], "exhaust")) {
        if (argc != 4 && argc != 6) { fprintf(stderr, "exhaust n m [part parts]\n"); return 2; }
        m = atoi(argv[3]);
        if (m < 1 || m > MAXM) { fprintf(stderr, "bad m\n"); return 2; }
        if (argc == 6) { ex_part = atoi(argv[4]); ex_parts = atoi(argv[5]); }
        if (ex_parts < 1 || ex_part < 0 || ex_part >= ex_parts) { fprintf(stderr, "bad part\n"); return 2; }
        exhaust(0, 0);
        printf("DONE exhaust n=%d m=%d part %d of %d: words=%llu covers=%llu\n", n, m, ex_part, ex_parts, ex_words, ex_covers);
        return 0;
    }
    fprintf(stderr, "unknown command\n");
    return 2;
}
