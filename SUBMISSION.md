# Erdős #541 — finite partial advance (Graham zero-sum census, n = 2..31)

Submitter: David Balsa <davidbp87@gmail.com>
Publication consent: yes.
Disclosure: this work was produced with AI assistance, Muse Spark 1.3.
David Balsa authorised the work and did not personally check the
mathematics. There has been no peer review.
Scope: finite partial result only — not a complete solution of
Erdős Problem #541 and not prize-eligible. The general statement is
already a theorem (see prior work); this is an exact finite census.

## Claim

For every modulus $2\le n\le31$, among all multisets of size $n$ over
$\mathbb Z_n$ whose nonempty zero-sum subsets all have the same size
$r$, every one has at most two distinct residues, and there are no
vacuous cases. Exact counts by $(n,r,\text{distinct residues})$ are
in `data/counts_by_r_distinct.csv`; every valid multiset is listed in
`data/valid_multisets.txt`; summary in `data/summary.csv`.

## Prior work declared

Erdős–Szemerédi 1976 (large primes); Gao–Hamidoune–Wang 2010
(arXiv:0902.4758, all moduli); Grynkiewicz 2011 (short proof,
exhaustive structural list); a December 2025/2026 formalisation
record located in search. Novelty check 2026-12-26 (Erdős Problem a
Day, Zenodo, DataCite, OEIS by description and by terms incl.
b-files/Links where a matching sequence is returned — none was
located): no Erdős Problem a Day submission and no December 2026
Zenodo claim for #541 was located. That is not a priority claim.

## Verification

`./run.sh` recompiles and reruns the census (pruned DFS with
subset-size DP), diffs regenerated data against `data/`, and runs an
independent Python brute-force/DP verification and negative
controls. See `README.md`.

Signed: David Balsa <davidbp87@gmail.com>
