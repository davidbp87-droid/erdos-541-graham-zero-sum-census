/* Independent brute force for Erdős #541 census, n=2..11.
 * Enumerates every multiset (nondecreasing sequence) and, at each
 * leaf, every nonempty subset via Gray code, directly from the
 * definition.  No pruning, no subset-size DP.  Output CSV counts
 * by (n,r,distinct) plus vacuous count per n on stderr. */
#include <stdio.h>
#include <string.h>

static int n, seq[16];
static long long valid_by[16][16], vacuous;

static void leaf(void) {
    int sizes_mask = 0;
    int sum = 0, sz = 0, prev_gray = 0;
    for (int mask = 1; mask < (1 << n); mask++) {
        int gray = mask ^ (mask >> 1);
        int diff = gray ^ prev_gray;
        int bit = __builtin_ctz((unsigned)diff);
        if (gray & diff) { sum += seq[bit]; sz++; }
        else { sum -= seq[bit]; sz--; }
        prev_gray = gray;
        if (((sum % n) + n) % n == 0) sizes_mask |= 1 << sz;
    }
    if (!sizes_mask) { vacuous++; return; }
    if (__builtin_popcount((unsigned)sizes_mask) == 1) {
        int r = __builtin_ctz((unsigned)sizes_mask);
        int d = 1;
        for (int i = 1; i < n; i++) if (seq[i] != seq[i - 1]) d++;
        valid_by[r][d]++;
    }
}

static void dfs(int pos, int start) {
    if (pos == n) { leaf(); return; }
    for (int v = start; v < n; v++) { seq[pos] = v; dfs(pos + 1, v); }
}

int main(void) {
    printf("n,r,distinct_residues,count\n");
    for (n = 2; n <= 11; n++) {
        memset(valid_by, 0, sizeof valid_by);
        vacuous = 0;
        dfs(0, 0);
        for (int r = 1; r <= n; r++)
            for (int d = 1; d <= n; d++)
                if (valid_by[r][d])
                    printf("%d,%d,%d,%lld\n", n, r, d, valid_by[r][d]);
        fprintf(stderr, "n=%d vacuous=%lld\n", n, vacuous);
        if (vacuous) return 1;
    }
    return 0;
}
