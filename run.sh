#!/bin/sh
# Clean-copy reproduction for Erdős #541 finite census (n=2..31).
set -eu
cd "$(dirname "$0")"
mkdir -p logs
CC="${CC:-cc}"
"$CC" -O2 -std=c11 -Wall -Wextra -o /tmp/census541 src/census541.c
nice -n 10 /tmp/census541 /tmp/valid_multisets.txt /tmp/summary.csv \
    > /tmp/counts_by_r_distinct.csv 2>/tmp/census541.stderr.log
diff -u data/counts_by_r_distinct.csv /tmp/counts_by_r_distinct.csv
diff -u data/summary.csv /tmp/summary.csv
diff -q data/valid_multisets.txt /tmp/valid_multisets.txt
echo "primary census reproduces data/ OK"
"$CC" -O2 -std=c11 -Wall -Wextra -o /tmp/brute541 src/brute541.c
nice -n 10 /tmp/brute541 > /tmp/brute_counts.csv 2>/tmp/brute541.stderr.log
diff -u data/brute_counts.csv /tmp/brute_counts.csv
echo "independent brute force reproduces data/brute_counts.csv OK"
nice -n 10 python3 src/verify541.py
nice -n 10 python3 src/negative_controls.py
echo "RUN541 PASS"
