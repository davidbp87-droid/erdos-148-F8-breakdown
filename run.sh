#!/bin/sh
# Reproduce the headline counts from a clean copy.
# Expected wall time: a few minutes (the k=8 skip-(2,3) count
# dominates; it is checkpointed in build/ and resumes if
# interrupted).
set -e
cd "$(dirname "$0")"
mkdir -p build
gcc -O3 -march=native -o build/count148 code/count148.c -lm
gcc -O2 -o build/verify2 code/verify2.c

echo "== k=7 full count (prefix 3)"
rm -f build/ckpt7.txt
nice -n 10 ./build/count148 7 build/ckpt7.txt 3 > build/log7.txt
awk '{s+=$4}END{print "F(7) =",s; if(s!=245765)exit 1}' build/ckpt7.txt

echo "== k=8 excluding prefix (2,3) (prefix 3, checkpointed)"
rm -f build/ckpt8_skip23.txt
SKIP_PREFIX=2,3 nice -n 10 ./build/count148 8 build/ckpt8_skip23.txt 3 > build/log8.txt
awk '{s+=$4}END{print "F(8) excl (2,3) =",s; if(s!=19959140)exit 1}' build/ckpt8_skip23.txt


echo "== second implementation (x-iteration last pair), selected prefixes"
for args in "8 2 6 7 34229" "8 4 5 6 77" "8 3 5 6 1527" "8 2 7 8 2074" "7 2 3 7 100023"; do
  set -- $args
  got=$(nice -n 10 ./build/verify2 "$1" "$2" "$3" "$4")
  echo "verify2 k=$1 prefix $2,$3,$4 -> $got (expected $5)"
  [ "$got" = "$5" ] || exit 1
done

echo "== python verification"
nice -n 10 python3 verify.py
echo "ALL PASS"
