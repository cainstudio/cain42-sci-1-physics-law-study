#!/bin/bash
# Checks hashes, then rebuilds and reruns screens 6 and 8 and the corrected 1% error run, and compares every line with the published logs.
cd "$(dirname "$0")" || exit 1
sha256sum -c --quiet SHA256SUMS || { echo "FAIL: a file differs from its published hash"; exit 1; }
T=$(mktemp -d ./rerun.XXXXXX); trap 'rm -r "$T"' EXIT
for k in 6 8; do
  g++ -O2 -std=c++17 -o "$T/s$k" dev/s$k.cpp || exit 1
  if [ $k = 6 ]; then "$T/s6" 3 > "$T/s6.log"; else "$T/s8" 3 300 > "$T/s8.log"; fi
  cmp "$T/s$k.log" dev/s$k.log || { echo "FAIL: screen $k differs"; exit 1; }
  echo "screen $k: every line matches"
done
g++ -O2 -std=c++17 -o "$T/sci1" correction/sci1.cpp || exit 1
"$T/sci1" dev 3 300 0.01 > "$T/corrected.log"
cmp "$T/corrected.log" correction/dev3_0.01.log || { echo "FAIL: corrected run differs"; exit 1; }
echo "corrected run, 1% error: every line matches"
(cd correction && python3 pair9.py dev3_0.log dev3_0.001.log dev3_0.01.log) | cmp - correction/pair9.txt || { echo "FAIL: corrected comparisons differ"; exit 1; }
echo "corrected comparisons match"
(cd final && python3 analyze.py raw_0.01.txt raw_0.001.txt raw_0.txt) | cmp - final/RESULTS.txt || { echo "FAIL: final results differ"; exit 1; }
echo "final results recompute exactly"
g++ -O2 -std=c++17 -o "$T/final" final/sci1.cpp || exit 1
"$T/final" final 1 300 0.01 101 | grep -P '^T\t' > "$T/final101.txt"
grep -P '^T\t101\t' final/raw_0.01.txt | cmp - "$T/final101.txt" || { echo "FAIL: final seed 101 differs"; exit 1; }
echo "final test, seed 101: every answer matches"
echo "ALL CHECKS PASS"
