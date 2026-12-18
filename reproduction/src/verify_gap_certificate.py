"""Reconstruct printed total variation values from the exact per-gap totals."""
from collections import defaultdict
from fractions import Fraction
from pathlib import Path
import csv
import sys

rows = {}
with Path(sys.argv[1] if len(sys.argv) > 1 else "matched_gap_certificate.csv").open() as f:
    for row in csv.DictReader(f):
        k,h,A,W,E = (int(row[x]) for x in
                     ("bits","gap","prime_pairs","wheel_pairs","joint_tv_numerator"))
        assert (k,h) not in rows and h > 0 and h % 2 == 0 and A > 0 and W > 0
        assert 0 <= E <= 2*A*W and E % 2 == 0
        rows[k,h] = A,W,E
pairs = defaultdict(int)
totals = defaultdict(Fraction)
for (k,h),(A,W,E) in rows.items():
    pairs[k] += A
    totals[k] += Fraction(E,W)
expected = {10:(74,"22.0174608"), 21:(73585,"1.6628461"),
            24:(513707,"0.6452598"), 26:(1894119,"0.3900021")}
assert set(pairs)==set(expected)
for k in sorted(pairs):
    n,text = expected[k]
    assert pairs[k] == n
    pct = 50*totals[k]/n
    assert abs(pct-Fraction(text)) < Fraction(1,20_000_000)
    print(f"{k} bits {n} pairs: {float(pct):.7f}%")
print(f"{len(rows)} gap records verified")
