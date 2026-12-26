# Erdős Problem #541 — Graham zero-sum census, moduli n = 2..31

Author/submitter: David Balsa <davidbp87@gmail.com>.
Produced with AI assistance (Muse Spark 1.3). David Balsa authorised
the work and did **not** personally check the mathematics. No peer
review. This is a **finite partial result only**: it is not a complete
solution of Erdős Problem #541 and is not prize-eligible.

## Problem

Let $a_1,\dots,a_p$ be residues modulo $p$. Suppose there is some $r$
such that every nonempty subset $S$ with $\sum_{i\in S}a_i\equiv0
\pmod p$ has $|S|=r$. Must there be at most two distinct residues
among the $a_i$? (Graham's conjecture.)

## Prior work (declared)

- Erdős–Szemerédi (1976) proved the conjecture for sufficiently large
  primes.
- Gao–Hamidoune–Wang, "Distinct length modular zero-sum
  subsequences: a proof of Graham's conjecture" (J. Number Theory
  2010; arXiv:0902.4758), proved the generalisation to every modulus
  $n$: a sequence of $n$ residues mod $n$ whose nonempty zero-sum
  subsequences all have one fixed length has at most two distinct
  values. Example families there include $1^{\,n-1}x$; for odd
  $n=2q+1$, $1^{\,n-2}(q+1)^2$; for even $n=2q$, $2^{\,q+r}1^{\,q-r}$
  with $r$ odd (in their notation).
- Grynkiewicz, "Note on a conjecture of Graham" (European J. Combin.
  2011), gave a short proof and an exhaustive structural list.
- A December 2025/2026 formalisation record for #541 was located in
  the novelty search. Declared, not relied on.

So the general statement is already a theorem; this package is an
exact finite census in a bounded range, not a new proof.

Novelty check dated **2026-12-26**: web searches for the statement
and recent claims; Erdős Problem a Day submissions; Zenodo and
DataCite (no December 2026 Zenodo claim and no Erdős Problem a Day
submission for #541 located); OEIS by description ("zero-sum
subsequence same length Graham") and by valid-count terms — no
matching OEIS sequence located (returned b-files were for unrelated
sequences), so there was no matching b-file/Links section to
inspect. Absence of a located source is not a priority claim.

## Finite claim

For every modulus $2\le n\le31$, exhaustive census of all
$\binom{2n-1}{n}$ multisets of size $n$ over $\mathbb Z_n$ whose
nonempty zero-sum subsets all have the same size $r$:

- every such multiset has at most two distinct residues
  (max distinct $=2$ throughout the range, confirming the theorem
  computationally in range);
- there are no vacuous cases (every size-$n$ multiset in range has a
  nonempty zero-sum subset);
- exact counts by $(n,r,\text{distinct residues})$ are in
  `data/counts_by_r_distinct.csv`, the summary by $n$ in
  `data/summary.csv`, and every valid multiset is listed in
  `data/valid_multisets.txt`.

Valid-multiset counts by $n$:

2: 2 | 3: 6
4: 10 | 5: 24
6: 20 | 7: 48
8: 44 | 9: 60
10: 72 | 11: 120
12: 68 | 13: 168
14: 156 | 15: 128
16: 184 | 17: 288
18: 204 | 19: 360
20: 232 | 21: 264
22: 420 | 23: 528
24: 280 | 25: 520
26: 600 | 27: 504
28: 492 | 29: 840
30: 464 | 31: 960

For prime $p$ in range the count is $(p-1)(p+1)$, with $p-1$
multisets for each $r$ except $r=(p+1)/2$, which has $2(p-1)$
(visible in the CSV; stated here only as a description of the
computed table, not as a proved formula for all $p$).

## Method

DFS over nondecreasing sequences (multisets), maintaining
$dp[s]$ = bitmask of subset sizes achieving sum $s\bmod n$. A branch
is pruned as soon as $dp[0]$ contains two distinct positive sizes,
since adding elements only adds subsets; leaves at size $n$ are
exactly the valid or vacuous multisets.

## Reproduction

```sh
./run.sh
```

compiles `src/census541.c`, reruns the census, diffs regenerated
data against `data/`, then runs independent Python verification
(`src/verify541.py`: brute force over all multisets and subsets for
$n\le8$, plus `src/brute541.c` direct subset enumeration for
$n\le11$; every listed valid multiset for $n\le31$ rechecked by an
independent generating-function DP) and negative controls
(`src/negative_controls.py`). Logs are in `logs/`.
