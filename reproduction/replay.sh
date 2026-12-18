#!/usr/bin/env bash
set -euo pipefail
root=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)
mode=${1:-quick}
case "$mode" in
  quick|full) ;;
  *) printf 'Usage: bash reproduction/replay.sh [quick|full]\n' >&2; exit 2 ;;
esac
work=$(mktemp -d)
trap 'rm -rf -- "$work"' EXIT
cd -- "$work"
cp -- "$root"/data/*.csv .
check() {
  local expected=$1
  shift
  "$@" > output.txt
  diff -u -- "$root/expected/$expected" output.txt
  cat output.txt
}
check fibers_replay.txt python3 "$root/src/check_fibers.py"
check gaps_certificate_replay.txt python3 "$root/src/verify_gap_certificate.py"
if [[ "$mode" == full ]]; then
  check polynomial_exchanges_replay.txt python3 "$root/src/check_polynomials_exchanges.py"
  for program in check_sidon check_matched_gaps check_matched_gaps_blocks; do
    "${CXX:-g++}" -O3 -std=c++17 "$root/src/$program.cpp" -o "$program"
  done
  check sidon_replay.txt ./check_sidon
  check gaps_replay.txt ./check_matched_gaps
  check gaps_blocks_replay.txt ./check_matched_gaps_blocks
  cmp -- "$root/data/matched_gap_certificate.csv" matched_gap_certificate.csv
  check gaps_certificate_replay.txt python3 "$root/src/verify_gap_certificate.py"
fi
printf '%s replay passed.\n' "$mode"
