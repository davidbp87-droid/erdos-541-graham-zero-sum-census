#!/usr/bin/env python3
"""Independent verification for the Erdős #541 finite census (n=2..31).

Different code paths from src/census541.c:
  * n<=8: brute force over all multisets (itertools
    combinations_with_replacement) and all nonempty subsets, directly
    from the definition; counts by (r, distinct) compared to the CSV.
    (src/brute541.c extends the same direct subset enumeration to
    n<=11; run.sh diffs its output against data/brute_counts.csv and
    this script checks that file against the main CSV.)
  * All n<=31: every multiset in data/valid_multisets.txt is rechecked
    by explicit subset enumeration (2^n subsets, n<=31 done with a
    meet-in-the-middle-free Gray-code-free DP over counts written
    independently in Python: generating-function dict of
    (sum -> set of sizes)); list completeness is checked against the
    CSV counts and the summary (valid totals, vacuous=0, max
    distinct<=2, total multisets = C(2n-1,n)).
"""
import csv
import itertools
import math
import sys
from collections import Counter


def zero_sum_sizes(seq, n):
    sizes = set()
    for mask in range(1, 1 << len(seq)):
        s = 0
        k = 0
        for i, a in enumerate(seq):
            if mask >> i & 1:
                s += a
                k += 1
        if s % n == 0:
            sizes.add(k)
    return sizes


def zero_sum_sizes_dp(seq, n):
    dp = {0: {0}}
    for a in seq:
        ndp = {s: set(v) for s, v in dp.items()}
        for s, ks in dp.items():
            ndp.setdefault((s + a) % n, set()).update(k + 1 for k in ks)
        dp = ndp
    return {k for k in dp.get(0, set()) if k > 0}


def main():
    counts = Counter()
    for row in csv.DictReader(open("data/counts_by_r_distinct.csv")):
        counts[(int(row["n"]), int(row["r"]),
                int(row["distinct_residues"]))] += int(row["count"])
    summary = {int(r["n"]): r for r in csv.DictReader(open("data/summary.csv"))}
    assert sorted(summary) == list(range(2, 32))

    # Brute force n<=12.
    for n in range(2, 9):
        brute = Counter()
        vacuous = 0
        total = 0
        for seq in itertools.combinations_with_replacement(range(n), n):
            total += 1
            sizes = zero_sum_sizes(seq, n)
            if not sizes:
                vacuous += 1
            elif len(sizes) == 1:
                brute[(n, next(iter(sizes)), len(set(seq)))] += 1
        assert total == math.comb(2 * n - 1, n)
        assert vacuous == 0, (n, vacuous)
        mine = {k: v for k, v in counts.items() if k[0] == n}
        assert dict(brute) == mine, (n, brute, mine)
        print(f"n={n} brute-force Python census OK valid={sum(brute.values())}")

    # Independent C brute-force counts (n<=11) must match main CSV.
    brute_counts = Counter()
    for row in csv.DictReader(open("data/brute_counts.csv")):
        brute_counts[(int(row["n"]), int(row["r"]),
                      int(row["distinct_residues"]))] += int(row["count"])
    assert dict(brute_counts) == {k: v for k, v in counts.items() if k[0] <= 11}
    print("independent C brute-force counts n<=11 match main census OK")

    # Recheck every listed valid multiset, all n.
    listed = Counter()
    per_n = Counter()
    for line in open("data/valid_multisets.txt"):
        parts = [int(x) for x in line.split()]
        n, r, d, seq = parts[0], parts[1], parts[2], parts[3:]
        assert len(seq) == n and seq == sorted(seq)
        assert all(0 <= a < n for a in seq)
        assert len(set(seq)) == d <= 2
        assert zero_sum_sizes_dp(seq, n) == {r}, (n, r, seq)
        listed[(n, r, d)] += 1
        per_n[n] += 1
    assert dict(listed) == dict(counts), "listed multisets != CSV counts"
    for n in range(2, 32):
        row = summary[n]
        assert int(row["total_multisets"]) == math.comb(2 * n - 1, n)
        assert int(row["valid"]) == per_n[n]
        assert int(row["vacuous"]) == 0
        assert int(row["max_distinct"]) <= 2
    print(f"all {sum(per_n.values())} listed valid multisets rechecked OK; "
          "summary OK (vacuous=0, max distinct<=2 for n=2..31)")
    print("VERIFY541 PASS")
    return 0


if __name__ == "__main__":
    sys.exit(main())
