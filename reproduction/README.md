# Reproduction guide

Run `bash reproduction/replay.sh quick` or `bash reproduction/replay.sh full`
from the repository root. Quick mode verifies the distinct AND/OR witnesses
and the matched-gap certificate with exact rational arithmetic. Full mode adds
the polynomial and balanced-exchange computations, the greedy Sidon prefix,
and the two matched-gap implementations; their results are compared with the
checked-in outputs.

- `data/fiber_witnesses.csv`: explicit output indices, not minimal witnesses.
- `data/matched_gap_certificate.csv`: one row per gap and scale. Columns are
  bit length, gap, observed prime-pair count, wheel-pair count and the integer
  numerator for joint total variation as defined in the manuscript.
- `expected/`: reference console outputs.
- `src/`: original standalone Python and C++ sources.

The two matched-gap implementations compare their ten-bit reference counts
against direct enumeration. The block implementation also writes the full CSV;
the wrapper compares that regenerated output with the supplied file before
checking its arithmetic. The polynomial program uses deterministic
Miller–Rabin for unsigned 64-bit values. The exchange calculations check
endpoint rounding at two decimal precisions. No programs here verify an
asymptotic claim.
