# Submission — Erdős #148 (partial)

Signed: David Balsa <davidbp87@gmail.com>
Consent to publish: yes.
Disclosure: produced with Muse (Meta) Spark 1.3; David authorised
the work and did not personally check the mathematics.
No peer review.

Claim (finite partial result only; #148 remains open, no prize,
no emerald/diamond claim): exact breakdown of F(8)=151182379
representations of 1 as a sum of 8 distinct unit fractions by the
first two denominators — (2,3)=131223239 (cited known value,
OEIS A347569(6), equivalently by subtraction), (2,4)=18420699,
(2,5)=1382115, (2,6)=47153, (2,7)=2770, (2,8)=235, (2,9)=12,
(3,4)=104401, (3,5)=1647, (3,6)=31, (4,5)=77, all other rows 0;
by first denominator 151076223 / 106079 / 77 for n1=2/3/4.
Every row except (2,3) is computed here (subtotal excluding (2,3):
19959140); F(7)=245765 and its breakdown are reproduced in full as
a control. F(9) is not claimed (attempted; infeasible with this
counter, see README).

Verification: ./run.sh from a clean copy recounts F(7) and
F(8) excluding (2,3) from scratch (checkpointed, nice -n 10),
recounts selected prefix tasks with a second implementation
(x-iteration last pair), and runs verify.py (brute force k<=6,
divisor-pair lemma vs brute pairs, independent Python F(7) count,
checkpoint reconciliation, negative controls). Clean-copy PASS
2026-12-29.

Novelty checked 29 Dec 2026 before computing and before publishing:
OEIS A006585/A076393/A347569/A349086/A280520 terms, b-files and
Links; OEIS term searches for the breakdown values (no hits);
Erdos Problem a Day #148 (open, no prize, no submissions; working
report F(1..7) only); teorth row 148; Zenodo/DataCite (three
1-Dec-2026 #148 deposits on near-largest-denominator counts, a
different statistic, declared in README); GitHub search erdos-148.
Negative searches are not a priority proof.
