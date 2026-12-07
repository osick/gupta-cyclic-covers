/* Second exact search for two-direction covers, written to be independent of bx.c in the test it uses.

   bx2 n L jmax [part parts]
   prints every cover of length L (two directions) without equal cyclic neighbours, letters in
   first-occurrence order, as bx enum does.

   Test used (at the leaves and for leaving branches early):
   Let the first k letters of the word be chosen, j = L - k letters still free. If the finished cyclic word
   reads p or reverse(p) going round once, the letters read inside the free arc are consecutive in the cyclic
   order of p and are at most j, so a cyclic interval of p of length n - j, or the reverse of one, is a
   subsequence of the chosen prefix (read as a linear word). For j = 0 this is exactly the definition:
   some cyclic shift of p or of reverse(p) is a subsequence of the word read linearly.
   The test is applied when j <= jmax. Permutations: one from each class under cyclic shift and reversal.

   Environment: BX2_CAP=c   every letter at most c times;
                BX2_EQ=1    equal cyclic neighbours allowed (then all words in first-occurrence order are listed).
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAXL 64
#define MAXN 10
static int n, L, jmax, cap = 1 << 20, eq = 0, cnt[MAXN];
static int (*perms)[MAXN]; static int np; static int *order;
static int w[MAXL], prv[MAXL + 1][MAXN];
static unsigned long long leaves, found, cut[MAXL]; static int part, parts = 1;

static void gen(int *a, int k) {
    if (k == n) { if (n >= 3 && a[1] > a[n-1]) return; memcpy(perms[np++], a, sizeof(int) * MAXN); return; }
    for (int i = k; i < n; i++) { int t=a[k]; a[k]=a[i]; a[i]=t; gen(a,k+1); t=a[k]; a[k]=a[i]; a[i]=t; }
}
static int possible(int k, const int *p) {
    int m = n - (L - k);
    if (m <= 1) return 1;
    for (int s = 0; s < n; s++) {
        int pos = k, t;                      /* forward interval p[s..s+m-1]: match from its last letter */
        for (t = m - 1; t >= 0; t--) { int a = p[(s + t) % n]; pos = prv[pos][a]; if (pos < 0) break; }
        if (t < 0) return 1;
        pos = k;                             /* reversed interval: p[s+m-1], ..., p[s]; its last letter is p[s] */
        for (t = 0; t < m; t++) { int a = p[(s + t) % n]; pos = prv[pos][a]; if (pos < 0) break; }
        if (t == m) return 1;
    }
    return 0;
}
static int all_possible(int k) {
    for (int q = 0; q < np; q++) if (!possible(k, perms[order[q]])) {
        if (q > 0) { int t = order[q]; order[q] = order[q/2]; order[q/2] = t; }
        return 0;
    }
    return 1;
}
static void rec(int k, int mx, unsigned key) {
    /* w[0..k-1] chosen, prv[k] valid */
    if (k == 5 && parts > 1 && (int)(key % (unsigned)parts) != part) return;
    if (L - k < n - 1 - mx) return;
    if (k == L) {
        if (!eq && w[L-1] == w[0]) return;
        leaves++;
        if (all_possible(L)) { found++; for (int i = 0; i < L; i++) putchar('1' + w[i]); putchar('\n'); }
        return;
    }
    if (L - k <= jmax && !all_possible(k)) { cut[k]++; return; }
    for (int a = 0; a <= mx + 1 && a < n; a++) {
        if (!eq && a == w[k-1]) continue;
        if (cnt[a] >= cap) continue;
        w[k] = a; cnt[a]++;
        memcpy(prv[k+1], prv[k], sizeof prv[k]); prv[k+1][a] = k;
        rec(k + 1, a > mx ? a : mx, key * 31u + (unsigned)a);
        cnt[a]--;
    }
}
int main(int argc, char **argv) {
    if (argc < 4) { fprintf(stderr, "bx2 n L jmax [part parts]\n"); return 2; }
    n = atoi(argv[1]); L = atoi(argv[2]); jmax = atoi(argv[3]);
    if (argc > 5) { part = atoi(argv[4]); parts = atoi(argv[5]); }
    long f = 1; for (int i = 2; i < n; i++) f *= i;
    perms = malloc(sizeof(*perms) * (f + 1)); order = malloc(sizeof(int) * (f + 1));
    int a[MAXN]; for (int i = 0; i < n; i++) a[i] = i; gen(a, 1);
    for (int i = 0; i < np; i++) order[i] = i;
    for (int x = 0; x < MAXN; x++) prv[0][x] = -1;
    if (getenv("BX2_CAP")) cap = atoi(getenv("BX2_CAP"));
    eq = getenv("BX2_EQ") != NULL;
    cnt[0] = 1;
    w[0] = 0; memcpy(prv[1], prv[0], sizeof prv[0]); prv[1][0] = 0;
    rec(1, 0, 0);
    fprintf(stderr, "DONE bx2 n=%d L=%d jmax=%d part %d of %d: full words tested=%llu covers=%llu; branches left at depth:", n, L, jmax, part, parts, leaves, found);
    for (int k = 0; k < L; k++) if (cut[k]) fprintf(stderr, " %d:%llu", k, cut[k]);
    fprintf(stderr, "\n");
    return 0;
}
