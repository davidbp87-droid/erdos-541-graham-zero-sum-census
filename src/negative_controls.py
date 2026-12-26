#!/usr/bin/env python3
"""Negative controls: mutated claims must be rejected / must not hold."""
import sys

sys.path.insert(0, "src")
from verify541 import zero_sum_sizes, zero_sum_sizes_dp


def main():
    # A multiset with zero-sum subsets of two sizes is invalid:
    # n=5, seq 0,0,1,1,1 has size-1 and size-2 zero sums (the zeros).
    assert zero_sum_sizes((0, 0, 1, 1, 1), 5) == {1, 2}
    # Mutating a valid example breaks it: 1^4 2 (n=5) is valid with
    # r=4? check directly, then mutate one entry.
    sizes = zero_sum_sizes_dp((1, 1, 1, 1, 2), 5)
    assert len(sizes) >= 1
    bad = zero_sum_sizes_dp((0, 1, 1, 1, 2), 5)
    assert len(bad) != 1 or bad != sizes
    # Three distinct residues example must not be valid (n=7):
    assert len(zero_sum_sizes((1, 1, 1, 1, 1, 2, 3), 7)) != 1
    # Claimed r mismatch: all-ones n=6 has zero-sum sizes {6} only,
    # so a claim r=3 is false.
    assert zero_sum_sizes_dp((1, 1, 1, 1, 1, 1), 6) == {6}
    print("NEGATIVE CONTROLS 541 PASS (mutations rejected as expected)")
    return 0


if __name__ == "__main__":
    sys.exit(main())
