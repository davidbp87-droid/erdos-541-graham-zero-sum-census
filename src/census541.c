/* Erdős #541 (Graham zero-sum) finite census, moduli n=2..31.
 *
 * For each n, enumerate every multiset of size n over Z_n (nondecreasing
 * sequences) whose nonempty zero-sum subsets all have the same size r.
 * DFS builds the multiset element by element, maintaining dp[s] = bitmask
 * of subset sizes achieving sum s.  Pruning: if dp[0] already contains
 * two distinct positive sizes, every completion is invalid (adding
 * elements only adds subsets), so the branch is cut.  Leaves reaching
 * size n therefore have at most one zero-sum size; vacuous leaves
 * (no nonempty zero-sum subset) are counted separately.
 *
 * Outputs:
 *   stdout: CSV counts by (n, r, distinct_residues)
 *   argv[1]: every valid multiset, one per line "n r d a1 a2 ... an"
 *   argv[2]: summary CSV by n (total multisets, valid, vacuous, max distinct)
 */
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <stdlib.h>

static int n;
static uint64_t dp[64];
static int seq[64];
static long long valid_by[64][64]; /* [r][distinct] */
static long long valid = 0, vacuous = 0;
static int maxdistinct = 0;
static FILE *listf;

static void dfs(int pos, int start) {
    if (__builtin_popcountll(dp[0] & ~1ULL) > 1) return; /* prune */
    if (pos == n) {
        uint64_t sizes = dp[0] & ~1ULL;
        if (!sizes) { vacuous++; return; }
        int r = __builtin_ctzll(sizes);
        int d = 1;
        for (int i = 1; i < n; i++) if (seq[i] != seq[i - 1]) d++;
        valid++;
        valid_by[r][d]++;
        if (d > maxdistinct) maxdistinct = d;
        if (listf) {
            fprintf(listf, "%d %d %d", n, r, d);
            for (int i = 0; i < n; i++) fprintf(listf, " %d", seq[i]);
            fprintf(listf, "\n");
        }
        return;
    }
    uint64_t saved[64];
    memcpy(saved, dp, sizeof(uint64_t) * (size_t)n);
    for (int v = start; v < n; v++) {
        uint64_t ndp[64];
        for (int s = 0; s < n; s++)
            ndp[s] = dp[s] | (dp[(s - v + n) % n] << 1);
        memcpy(dp, ndp, sizeof(uint64_t) * (size_t)n);
        seq[pos] = v;
        dfs(pos + 1, v);
        memcpy(dp, saved, sizeof(uint64_t) * (size_t)n);
    }
}

static long long binom_ll(int N, int K) {
    long long c = 1;
    for (int i = 1; i <= K; i++) c = c * (N - K + i) / i;
    return c;
}

int main(int argc, char **argv) {
    listf = (argc > 1) ? fopen(argv[1], "w") : NULL;
    FILE *sumf = (argc > 2) ? fopen(argv[2], "w") : NULL;
    if ((argc > 1 && !listf) || (argc > 2 && !sumf)) { perror("fopen"); return 1; }
    printf("n,r,distinct_residues,count\n");
    if (sumf) fprintf(sumf, "n,total_multisets,valid,vacuous,max_distinct\n");
    for (n = 2; n <= 31; n++) {
        memset(dp, 0, sizeof dp);
        memset(valid_by, 0, sizeof valid_by);
        dp[0] = 1;
        valid = vacuous = 0;
        maxdistinct = 0;
        dfs(0, 0);
        for (int r = 1; r <= n; r++)
            for (int d = 1; d <= n; d++)
                if (valid_by[r][d])
                    printf("%d,%d,%d,%lld\n", n, r, d, valid_by[r][d]);
        fflush(stdout);
        if (sumf)
            fprintf(sumf, "%d,%lld,%lld,%lld,%d\n", n,
                    binom_ll(2 * n - 1, n), valid, vacuous, maxdistinct);
        fprintf(stderr, "n=%d valid=%lld vacuous=%lld maxdistinct=%d\n",
                n, valid, vacuous, maxdistinct);
    }
    if (listf) fclose(listf);
    if (sumf) fclose(sumf);
    return 0;
}
