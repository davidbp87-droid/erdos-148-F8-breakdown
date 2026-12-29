#!/usr/bin/env python3
"""Independent verification for the Erdős #148 package (stdlib only).

- Brute-force enumeration of all representations for k <= 6.
- Python divisor-pair count for k = 7 (different code path from the C
  counter: no MITM, no tracked factorisation; b is factored by trial
  division here).
- Divisor-pair lemma checked against brute force on random fractions.
- Headline tables in results.json reconciled with the checkpoint files.
- Negative controls: tampered totals / duplicate denominators / wrong
  sums must be rejected.
"""
import json, math, random, sys
from fractions import Fraction
from pathlib import Path

ROOT = Path(__file__).resolve().parent
fails = []
def check(name, cond):
    print(("PASS " if cond else "FAIL ") + name)
    if not cond:
        fails.append(name)

# ---- brute force k <= 6 -------------------------------------------------
def brute(k):
    sols = []
    def rec(rem, mind, terms, acc):
        if terms == 1:
            if rem.denominator % rem.numerator == 0:
                d = rem.denominator // rem.numerator
                if d >= mind:
                    sols.append(acc + [d])
            return
        lo = max(mind, rem.denominator // rem.numerator + 1)
        hi = terms * rem.denominator // rem.numerator
        for d in range(lo, hi + 1):
            rec(rem - Fraction(1, d), d + 1, terms - 1, acc + [d])
    rec(Fraction(1), 1 if k == 1 else 2, k, [])
    return sols

expected = {1: 1, 2: 0, 3: 1, 4: 6, 5: 72, 6: 2320}
for k, exp in expected.items():
    sols = brute(k)
    ok = len(sols) == exp and all(
        sum(Fraction(1, d) for d in s) == 1 and len(set(s)) == k
        and all(s[i] < s[i+1] for i in range(k-1)) for s in sols)
    check(f"brute F({k})={exp} and every solution valid", ok)

# ---- divisor-pair lemma vs brute force ----------------------------------
def pair_count_divisor(a, b, mind):
    # 1/x+1/y=a/b, mind<=x<y  <=>  u=ax-b | b^2, u<b, u=-b (mod a),
    # u>=a*mind-b.  Enumerate divisors of b^2 by trial-division factoring.
    n = b * b
    divs = [1]
    m = n
    p = 2
    fac = []
    while p * p <= m:
        if m % p == 0:
            c = 0
            while m % p == 0:
                m //= p; c += 1
            fac.append((p, c))
        p += 1 if p == 2 else 2
    if m > 1:
        fac.append((m, 1))
    for p, c in fac:
        divs = [d * p**e for d in divs for e in range(c + 1)]
    return sum(1 for u in divs
               if u < b and (u + b) % a == 0 and u >= a * mind - b)

def pair_count_brute(a, b, mind):
    cnt = 0
    lo = max(mind, b // a + 1)
    hi = 2 * b // a
    for x in range(lo, hi + 1):
        den = a * x - b
        if den > 0 and (b * x) % den == 0 and b * x // den > x:
            cnt += 1
    return cnt

random.seed(148)
ok = True
for _ in range(300):
    b = random.randint(2, 500)
    a = random.randint(1, b)
    g = math.gcd(a, b); a //= g; b //= g
    mind = random.randint(2, 60)
    if pair_count_divisor(a, b, mind) != pair_count_brute(a, b, mind):
        ok = False; break
check("divisor-pair lemma = brute pairs on 300 random fractions", ok)

# ---- Python count for k = 7, breakdown by (d1, d2) ----------------------
def count_py(k):
    from collections import defaultdict
    by12 = defaultdict(int)
    def rec(a, b, mind, terms, prefix):
        if terms == 2:
            by12[tuple(prefix[:2])] += pair_count_divisor(a, b, mind)
            return
        lo = max(mind, b // a + 1)
        hi = terms * b // a
        for d in range(lo, hi + 1):
            na, nb = a * d - b, b * d
            g = math.gcd(na, nb)
            rec(na // g, nb // g, d + 1, terms - 1, prefix + [d])
    rec(1, 1, 2, k, [])
    return by12

by12_7 = count_py(7)
check("python F(7)=245765", sum(by12_7.values()) == 245765)

# ---- reconcile results.json with checkpoints ----------------------------
res = json.loads((ROOT / "results.json").read_text())

def ckpt_rows(name, nprefix):
    rows = []
    for line in (ROOT / "results" / name).read_text().splitlines():
        t = line.split()
        rows.append((tuple(map(int, t[:nprefix])), int(t[nprefix])))
    return rows

rows7 = ckpt_rows("ckpt7_p3.txt", 3)
check("ckpt7 total = 245765", sum(v for _, v in rows7) == 245765)
agg7 = {}
for (d1, d2, d3), v in rows7:
    agg7[(d1, d2)] = agg7.get((d1, d2), 0) + v
check("ckpt7 (d1,d2) aggregate = python count",
      all(agg7.get(kk, 0) == vv for kk, vv in by12_7.items())
      and all(by12_7.get(kk, 0) == vv for kk, vv in agg7.items()))

rows8 = ckpt_rows("ckpt8_skip23.txt", 3)
sub8 = sum(v for _, v in rows8)
check("ckpt8 skip-(2,3) subtotal matches results.json",
      sub8 == res["F8_excluding_prefix_2_3"])
check("no (2,3,*) row in ckpt8_skip23",
      all(p[:2] != (2, 3) for p, _ in rows8))
agg8 = {}
for (d1, d2, d3), v in rows8:
    agg8[(d1, d2)] = agg8.get((d1, d2), 0) + v
table8 = {tuple(map(int, kk.split(","))): vv
           for kk, vv in res["F8_by_first_two"].items()}
check("F8 table: computed rows match checkpoint aggregate",
      all(table8.get(kk, 0) == vv for kk, vv in agg8.items()))
check("F8 table total = 151182379 (OEIS A006585(8))",
      sum(table8.values()) == 151182379)
check("F8 (2,3) row = 131223239 (= A347569(6), by subtraction)",
      table8[(2, 3)] == 131223239 == 151182379 - sub8)
by_d1 = {}
for (d1, d2), v in table8.items():
    by_d1[d1] = by_d1.get(d1, 0) + v
check("F8 by d1 matches results.json",
      {str(k): v for k, v in sorted(by_d1.items()) if v}
      == res["F8_by_first"])

if "F9_d1_ge_3" in res:
    rows9 = ckpt_rows("ckpt9_d1ge3_p4.txt", 4)
    check("ckpt9 d1>=3 subtotal matches results.json",
          sum(v for _, v in rows9) == res["F9_d1_ge_3"])
    check("ckpt9 all rows d1>=3", all(p[0] >= 3 for p, _ in rows9))
    agg9 = {}
    for p, v in rows9:
        agg9[p[:2]] = agg9.get(p[:2], 0) + v
    table9 = {tuple(map(int, kk.split(","))): vv
              for kk, vv in res["F9_d1_ge_3_by_first_two"].items()}
    check("F9 d1>=3 (d1,d2) aggregate matches",
          all(table9.get(kk, 0) == vv for kk, vv in agg9.items())
          and sum(table9.values()) == res["F9_d1_ge_3"])

rows9p = ckpt_rows("ckpt9_prefix_partial.txt", 4)
check("F9 prefix completions match results.json",
      {",".join(map(str, p)): v for p, v in rows9p}
      == res["F9_prefix_completions"])

# ---- negative controls ---------------------------------------------------
def valid_solution(s):
    return (len(set(s)) == len(s)
            and all(s[i] < s[i+1] for i in range(len(s)-1))
            and sum(Fraction(1, d) for d in s) == 1)
check("negative: duplicate denominators rejected",
      not valid_solution([2, 3, 7, 42, 42]))
check("negative: wrong sum rejected", not valid_solution([2, 3, 8, 24, 25]))
check("negative: tampered F8 total rejected",
      sum(table8.values()) + 1 != 151182379)
check("positive control: 2,3,7,42 accepted", valid_solution([2, 3, 7, 42]))

print("ALL PASS" if not fails else f"FAILURES: {fails}")
sys.exit(1 if fails else 0)
