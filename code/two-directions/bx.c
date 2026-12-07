/* Exact search for cyclic words over 1..n that cover every permutation.
   mode 1: p must be a subsequence of a rotation of w.
   mode 2: p or its reverse must be (equivalently: p can be read clockwise or counterclockwise).

   Symmetries used: coverage of p is the same for all cyclic shifts of p (and in mode 2 for the reverse of p),
   so only permutations with p[0] = 1 are tested (in mode 2 only those with p[1] < p[n-1]).
   Being a cover is kept by every renaming of the letters, every rotation and (mode 2 always; mode 1 too,
   because w covers p iff reverse(w) covers reverse(p)) the reversal of the word.

   bx enum n mode L [part parts]
       prints every cover of length L without equal cyclic neighbours whose letters appear for the first time
       in the order 1, 2, ..., n ("first-occurrence order"), starting with 1. Every cover without equal
       neighbours is a rotation and renaming of one of these.
   bx test n mode            reads words (digits) from stdin, prints "word 0/1"
   bx ext n mode k           reads words over 1..n-1 from stdin (equal neighbours allowed), inserts k copies of
                             the letter n into k different gaps (every gap between equal neighbours must get one)
                             and prints the results that are covers
   bx extm n mode k          as ext, but several copies may go into one gap and no gap is forced
   bx canon n                reads words, prints for each the least word (as a string) among all rotations and
                             reversals, each renamed to first-occurrence order
   bx canonf n               reads words, prints only those that are their own least form
   bx dbl                    reads words, prints every word obtained by doubling one letter (x -> x x)
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAXL 64
#define MAXN 10
static int n, mode, L;
static int (*perms)[MAXN]; static int np; static int *order;   /* order: move-to-front list of perm indices */
static int w[MAXL];
static int nxt[2*MAXL+1][MAXN], prv[2*MAXL+1][MAXN];

static void gen(int *a, int k) {
    if (k == n) { if (mode == 2 && n >= 3 && a[1] > a[n-1]) return; memcpy(perms[np++], a, sizeof(int)*MAXN); return; }
    for (int i = k; i < n; i++) { int t=a[k]; a[k]=a[i]; a[i]=t; gen(a,k+1); t=a[k]; a[k]=a[i]; a[i]=t; }
}
static void init_perms(void) {
    long f = 1; for (int i = 2; i < n; i++) f *= i;
    perms = malloc(sizeof(*perms) * (f + 1)); order = malloc(sizeof(int) * (f + 1));
    int a[MAXN]; for (int i = 0; i < n; i++) a[i] = i; np = 0; gen(a, 1);
    for (int i = 0; i < np; i++) order[i] = i;
}
static void tables(void) {
    int last[MAXN];
    for (int a = 0; a < n; a++) last[a] = 1<<20;
    for (int i = 2*L-1; i >= 0; i--) { for (int a = 0; a < n; a++) nxt[i][a] = last[a]; last[w[i % L]] = i; }
    if (mode == 2) {
        for (int a = 0; a < n; a++) last[a] = -(1<<20);
        for (int i = 0; i < 2*L; i++) { for (int a = 0; a < n; a++) prv[i][a] = last[a]; last[w[i % L]] = i; }
    }
}
static int covers_p(const int *p) {
    for (int r = 0; r < L; r++) if (w[r] == p[0]) {
        int pos = r, j;
        for (j = 1; j < n; j++) { pos = nxt[pos][p[j]]; if (pos >= r + L) break; }
        if (j == n) return 1;
        if (mode == 2) {
            pos = r + L;
            for (j = 1; j < n; j++) { pos = prv[pos][p[j]]; if (pos <= r) break; }
            if (j == n) return 1;
        }
    }
    return 0;
}
static int covers_all(void) {
    tables();
    for (int q = 0; q < np; q++) if (!covers_p(perms[order[q]])) {
        if (q > 0) { int t = order[q]; order[q] = order[q/2]; order[q/2] = t; }
        return 0;
    }
    return 1;
}
static void print_w(void) { for (int i = 0; i < L; i++) putchar('1' + w[i]); putchar('\n'); }
static unsigned long long leaves, found; static int part, parts = 1;
static void rec(int k, int mx, unsigned key) {
    if (k == 5 && parts > 1 && (int)(key % (unsigned)parts) != part) return;
    if (L - k < n - 1 - mx) return;
    if (k == L) { if (w[L-1] == w[0]) return; leaves++; if (covers_all()) { found++; print_w(); } return; }
    for (int a = 0; a <= mx + 1 && a < n; a++) {
        if (a == w[k-1]) continue;
        w[k] = a; rec(k + 1, a > mx ? a : mx, key * 31u + (unsigned)a);
    }
}
static int readword(char *buf) {
    if (!fgets(buf, 256, stdin)) return 0;
    L = 0; while (buf[L] >= '1' && buf[L] <= '9') { w[L] = buf[L] - '1'; L++; }
    return 1;
}
static void canon(int *out) {
    int best[MAXL], cur[MAXL], map[MAXN]; int have = 0;
    for (int rev = 0; rev < 2; rev++) for (int r = 0; r < L; r++) {
        int m = 0; for (int a = 0; a < MAXN; a++) map[a] = -1;
        for (int i = 0; i < L; i++) { int x = w[rev ? ((r - i) % L + L) % L : (r + i) % L]; if (map[x] < 0) map[x] = m++; cur[i] = map[x]; }
        if (!have || memcmp(cur, best, sizeof(int) * L) < 0) {
            int less = !have; if (have) for (int i = 0; i < L; i++) if (cur[i] != best[i]) { less = cur[i] < best[i]; break; }
            if (less) { memcpy(best, cur, sizeof(int) * L); have = 1; }
        }
    }
    memcpy(out, best, sizeof(int) * L);
}
int main(int argc, char **argv) {
    char buf[256];
    if (argc >= 2 && !strcmp(argv[1], "dbl")) {
        while (readword(buf)) for (int i = 0; i < L; i++) { for (int j = 0; j < L; j++) { putchar('1' + w[j]); if (j == i) putchar('1' + w[j]); } putchar('\n'); }
        return 0;
    }
    if (argc < 3) { fprintf(stderr, "see head of bx.c\n"); return 2; }
    n = atoi(argv[2]);
    if (!strcmp(argv[1], "canon") || !strcmp(argv[1], "canonf")) {
        int out[MAXL], filter = !strcmp(argv[1], "canonf");   /* canonf: print the word only if it is its own least form */
        while (readword(buf)) {
            canon(out);
            if (filter && memcmp(out, w, sizeof(int) * L)) continue;
            for (int i = 0; i < L; i++) putchar('1' + out[i]); putchar('\n');
        }
        return 0;
    }
    mode = atoi(argv[3]); init_perms();
    if (!strcmp(argv[1], "enum")) {
        L = atoi(argv[4]); if (argc > 6) { part = atoi(argv[5]); parts = atoi(argv[6]); }
        w[0] = 0; rec(1, 0, 0);
        fprintf(stderr, "DONE enum n=%d mode=%d L=%d part %d of %d: words tested=%llu covers=%llu\n", n, mode, L, part, parts, leaves, found);
        return 0;
    }
    if (!strcmp(argv[1], "test")) {
        while (readword(buf)) { for (int i = 0; i < L; i++) putchar('1' + w[i]); printf(" %d\n", covers_all()); }
        return 0;
    }
    if (!strcmp(argv[1], "extm")) {     /* as ext, but several copies may go into the same gap, and no gap is forced */
        int k = atoi(argv[4]); unsigned long long bases = 0, tested = 0, cov = 0;
        int u[MAXL], Lu, gap[MAXL];
        while (readword(buf)) {
            bases++; Lu = L; memcpy(u, w, sizeof(int) * Lu);
            for (int i = 0; i < k; i++) gap[i] = 0;          /* gap[0] <= gap[1] <= ... ; gap g is after u[g] */
            for (;;) {
                int c[MAXL]; memset(c, 0, sizeof c); for (int i = 0; i < k; i++) c[gap[i]]++;
                L = 0; for (int i = 0; i < Lu; i++) { w[L++] = u[i]; for (int t = 0; t < c[i]; t++) w[L++] = n - 1; }
                tested++; if (covers_all()) { cov++; print_w(); }
                int i = k - 1; while (i >= 0 && gap[i] == Lu - 1) i--;
                if (i < 0) break;
                gap[i]++; for (int j = i + 1; j < k; j++) gap[j] = gap[i];
            }
        }
        fprintf(stderr, "DONE extm n=%d mode=%d k=%d: base words=%llu words tested=%llu covers=%llu\n", n, mode, k, bases, tested, cov);
        return 0;
    }
    if (!strcmp(argv[1], "ext")) {
        int k = atoi(argv[4]); unsigned long long bases = 0, tested = 0, cov = 0;
        int u[MAXL], Lu, gap[MAXL];
        while (readword(buf)) {
            bases++; Lu = L; memcpy(u, w, sizeof(int) * Lu);
            int forced = 0; unsigned long long fmask = 0;
            for (int i = 0; i < Lu; i++) if (u[i] == u[(i + 1) % Lu]) { forced++; fmask |= 1ULL << i; }   /* gap i is after u[i] */
            if (forced > k || k > Lu) continue;
            /* choose k gaps among Lu, superset of fmask */
            for (int i = 0; i < k; i++) gap[i] = i;
            for (;;) {
                unsigned long long m = 0; for (int i = 0; i < k; i++) m |= 1ULL << gap[i];
                if ((m & fmask) == fmask) {
                    L = 0; for (int i = 0; i < Lu; i++) { w[L++] = u[i]; if (m >> i & 1) w[L++] = n - 1; }
                    tested++; if (covers_all()) { cov++; print_w(); }
                }
                int i = k - 1; while (i >= 0 && gap[i] == Lu - k + i) i--;
                if (i < 0) break;
                gap[i]++; for (int j = i + 1; j < k; j++) gap[j] = gap[j-1] + 1;
            }
        }
        fprintf(stderr, "DONE ext n=%d mode=%d k=%d: base words=%llu words tested=%llu covers=%llu\n", n, mode, k, bases, tested, cov);
        return 0;
    }
    return 2;
}
