/* plain.c: plain test by the definition, for n up to 12. All n! permutations, one after the other.
   A permutation p counts as covered if p or reverse(p) is a subsequence of some rotation of the word
   (every rotation is tried, by scanning the letters). No classes, no tables, no symmetry.
   plain n word            letters 1-9, then a b c for 10 11 12
   plain n runs a..b ...   the word is the concatenation of the runs
   PLAIN_ONE=1: one direction only (p itself must be a subsequence of a rotation). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int n, L, w[256], one;
static int sub(const int *p, int r) {            /* is p a subsequence of the rotation starting at r? */
    int j = 0;
    for (int t = 0; t < L && j < n; t++) { int i = r + t; if (i >= L) i -= L; if (w[i] == p[j]) j++; }
    return j == n;
}
int main(int argc, char **argv) {
    if (argc < 3) { fprintf(stderr, "plain n word | plain n runs a..b ...\n"); return 2; }
    n = atoi(argv[1]); one = getenv("PLAIN_ONE") != NULL;
    if (!strcmp(argv[2], "runs")) {
        for (int i = 3; i < argc; i++) { int a, b; if (sscanf(argv[i], "%d..%d", &a, &b) != 2) return 2;
            if (a <= b) for (int x = a; x <= b; x++) w[L++] = x; else for (int x = a; x >= b; x--) w[L++] = x; }
    } else for (const char *c = argv[2]; *c; c++) w[L++] = *c <= '9' ? *c - '0' : *c - 'a' + 10;
    for (int i = 0; i < L; i++) if (w[i] < 1 || w[i] > n) { fprintf(stderr, "bad letter\n"); return 2; }
    int p[16], q[16]; unsigned long long cnt = 0, bad = 0; int firstbad[16];
    for (int i = 0; i < n; i++) p[i] = i + 1;
    for (;;) {
        cnt++;
        for (int i = 0; i < n; i++) q[i] = p[n - 1 - i];
        int ok = 0;
        for (int r = 0; r < L && !ok; r++) ok = sub(p, r) || (!one && sub(q, r));
        if (!ok) { if (!bad) memcpy(firstbad, p, sizeof firstbad); bad++; }
        int i = n - 2; while (i >= 0 && p[i] > p[i + 1]) i--;      /* next permutation in lexicographic order */
        if (i < 0) break;
        int j = n - 1; while (p[j] < p[i]) j--;
        int t = p[i]; p[i] = p[j]; p[j] = t;
        for (int a = i + 1, b = n - 1; a < b; a++, b--) { t = p[a]; p[a] = p[b]; p[b] = t; }
    }
    printf("n=%d length=%d %s word", n, L, one ? "one direction" : "two directions");
    for (int i = 0; i < L; i++) printf(" %d", w[i]);
    printf(": permutations tested %llu, not covered %llu", cnt, bad);
    if (bad) { printf(", first"); for (int i = 0; i < n; i++) printf(" %d", firstbad[i]); }
    printf(" => %s\n", bad ? "NOT A COVER" : "COVER");
    return bad ? 1 : 0;
}
