# Erdős Problem #148 — exact breakdown of F(8) by first denominators

**Result (finite partial result, not a solution of #148, no prize
eligibility — #148 has no prize listed — and no emerald/diamond
claim).** Let F(k) be the number of representations
1 = 1/n₁ + … + 1/n_k with 1 ≤ n₁ < … < n_k. We compute exactly:

- the breakdown of **F(8) = 151182379** by the first two denominators
  (table below; every row except (2,3) is computed here, the (2,3) row
  is the cited known value, equivalently obtained by subtraction);
- the analogous breakdown of F(7) = 245765 (in `results.json`),
  computed in full here as a control.

## Problem

Erdős #148 (open, no prize) asks for good estimates of F(k).
F(1..8) = 1, 0, 1, 6, 72, 2320, 245765, 151182379 (OEIS A006585;
a(8) by John Dethridge, 2004). The asymptotic question is not
resolved here.

## Headline table: F(8) by (n₁, n₂)

| (n₁,n₂) | count |
|---|---:|
| (2,3) | 131223239 |
| (2,4) | 18420699 |
| (2,5) | 1382115 |
| (2,6) | 47153 |
| (2,7) | 2770 |
| (2,8) | 235 |
| (2,9) | 12 |
| (3,4) | 104401 |
| (3,5) | 1647 |
| (3,6) | 31 |
| (4,5) | 77 |
| **total** | **151182379** |

By first denominator: n₁=2: 151076223; n₁=3: 106079; n₁=4: 77;
n₁≥5: 0. All other (n₁,n₂) rows are 0 (the checkpoint file
`results/ckpt8_skip23.txt` lists every (n₁,n₂,n₃) prefix task,
including the zero rows).

The (2,3) row is the number of 6-term representations of 1/6, i.e.
OEIS A347569(6) = 131223239, and also 151182379 − 19959140, where
19959140 is our computed subtotal over all prefixes except (2,3).
We did **not** recompute the (2,3) branch directly: with our counter
it is by far the most expensive branch (the Sylvester-type branch),
and its value is already in the literature. Every other row is
computed here from scratch. The (2,4) row likewise equals
A347569(4) = 18420699 (6-term representations of 1/4), which our
computation reproduces independently — a useful control.

F(9) itself remains unknown to us and is not claimed: with our
counter even single prefix tasks of the n₁=2 branch (e.g. (2,3,8,25))
and of the n₁≥3 branch (e.g. (3,4,5,8), unfinished after ~4 minutes
of CPU) exceed 10⁹ divisor generations, consistent with F(9) being
absent from OEIS A006585 since a(8) in 2004. Two exact F(9) prefix
counts were completed as a by-product and are recorded in
`results.json`: (3,4,5,6) → 13844524 and (3,4,5,7) → 10242416
completions; no F(9) subtotal over a clean class is claimed.

## Method

Depth-first search on the remainder a/b (reduced), choosing the next
denominator d with b/a < d ≤ (terms)·b/a. The last two terms are
counted without enumerating solutions: 1/x + 1/y = a/b with
mind ≤ x < y iff u := ax − b divides b², u < b, u ≡ −b (mod a) and
u ≥ a·mind − b (then a | v + b for v = b²/u automatically, since
gcd(a,b)=1). The factorisation of b is tracked through the search
(prime factors of b are among the chosen denominators), so divisors
of b² are generated from exponents; for large divisor counts a
meet-in-the-middle variant splits the primes into two halves, sorts
one half's divisors by residue mod a, and counts pairs by binary
search. Tasks are split by the first 3 (k=8) or 4 (k=9) denominators
and checkpointed to a file after each task (`nice -n 10`), so an
interrupted run resumes.

Controls: F(5)=72, F(6)=2320, F(7)=245765 reproduced in full;
F(8) rows (2,4) and total match OEIS; see Verification.

## Verification (adversarial, second implementation, controls)

`./run.sh` from a clean copy: recompiles, recounts F(7) in full,
recounts F(8) excluding (2,3) from scratch (≈1–2 minutes,
checkpointed in `build/`), then:

- `code/verify2.c` — a second implementation (plain DFS, last pair
  by iterating x; no divisor enumeration, no MITM, no tracked
  factorisation) — recounts selected prefix tasks
  (8: (2,6,7)=34229, (4,5,6)=77, (3,5,6)=1527, (2,7,8)=2074;
  7: (2,3,7)=100023), all matching the checkpoint files;
- `verify.py` (stdlib only) — brute-force enumeration for k≤6 with
  every solution checked; the divisor-pair lemma against brute-force
  pairs on 300 random fractions; an independent Python count of
  F(7) and its (n₁,n₂) breakdown; reconciliation of `results.json`
  with all checkpoint files; negative controls (duplicate
  denominators, wrong sum, tampered total) rejected.

## Novelty check (29 December 2026, before computing and again
before publishing; negative searches are not a priority proof)

- OEIS A006585 (F(k)): terms to a(8)=151182379, b-file ends at 8,
  Links checked (Browning–Elsholtz, Konyagin, Le Brun, Louwsma).
  A076393 (Vardi constant, the other sequence teorth lists for
  #148): terms, b-file to 105 digits, Links checked (incl.
  Crawford's 2019 thesis on representations of 1, van Doorn–Tang
  2025). A347569 (6-term representations of 1/n): values used above
  as controls. A349086 (6-term representations of rationals):
  b-file to 36. A280520 (triangle by sum): b-file to row 8.
  OEIS term searches for 151076223, for
  131223239,18420699,1382115, for 104401,1647,31 and for 1382115
  returned no sequence on 29 Dec 2026.
- Erdős Problem a Day #148 page: open, no prize, **no submissions**
  listed; its July-2026 working report recomputes F(1..7) only.
- teorth/erdosproblems row 148 (read 29 Dec 2026): open, no prize,
  OEIS A076393/A006585, 3 forum posts.
- Zenodo API: no record for "Erdos 148" as such and none containing
  151182379; three deposits of 1 Dec 2026 on #148 concern exact
  counts near the largest denominator (A002966/A006585), a different
  statistic, declared here and not duplicated. DataCite API query
  for Erdős 148 returned no relevant record on 29 Dec 2026.
- GitHub repository search `erdos-148`: six repositories, on upper/
  lower bounds (Lean) and related work; none with an F(8) breakdown located.
- Triage note: no complete-closable problem in #1–300 survived
  triage in this front (open prize problems are asymptotic, heavily
  worked, or have Dec-2026 complete claims by others, which were
  not duplicated; the special list and the at-tanda problems were
  left intact). #592 untouched. F(9) in full was attempted first
  and abandoned as infeasible with this counter (see above); the
  exact subtotals here are the fallback finite partial.

## Disclosure

Signed David Balsa <davidbp87@gmail.com>, consent to publish: yes.
Produced with Muse (Meta) Spark 1.3; David authorised the work and
did not personally check the mathematics. No peer review.
