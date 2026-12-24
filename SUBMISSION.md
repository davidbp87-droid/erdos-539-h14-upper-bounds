# Submission — Erdős Problem #539 (partial, finite upper bounds)

**Claim.** With h(n) = min |{a/gcd(a,b) : a, b ∈ A}| over n-element
sets A of positive integers:
10 ≤ h(14) ≤ 11, h(15) ≤ 12, h(16) ≤ 12, h(17) ≤ 13, h(18) ≤ 13,
h(20) ≤ 14 (lower bound 10 in each case). This extends the exact
table h(5..13) = 5, 6, 6, 7, 8, 8, 9, 10, 10 (submission 7ecfr6,
reviewed 23 Dec 2026) by explicit witnesses. No exact value beyond
n = 13 is claimed; h(14) ∈ {10, 11} is left open. The growth order
of #539 remains open.

**Proof sketch.** Lower bounds: h is nondecreasing (deleting an
element shrinks Q(A)), so h(n) ≥ h(13) = 10 for n ≥ 13 by the cited
verified value. Upper bounds: explicit two-prime sets
A = {2^x 3^y} in `witnesses.json`; e.g. for n = 14,
A = {18, 24, 27, 36, 48, 54, 72, 81, 96, 108, 144, 162, 216, 288}
with Q(A) = {1, 2, 3, 4, 6, 8, 9, 12, 16, 27, 32}.

**How to check.** `python3 verify.py` (standard library only)
recomputes Q(A) from the integers via gcd, checks all counts and
the monotonicity arithmetic, and runs negative controls.
`search_anneal.c` + `logs/search.log` document the annealing search
that found the witnesses; the search is not part of the proof.

**Novelty.** Searches on 24 December 2026 found exact values only
through h(13) and no h(14) determination or n = 14–20 upper-bound
table. Bounded search, not a proof of priority.

**Disclosure.** Produced with AI assistance (Muse (Meta) Spark 1.3,
with adversarial self-audit; no independent adversarial subagent
review was available in this run), authorised by David Balsa, who
did not personally check the mathematics. Publication consent: yes.
Not peer reviewed. Partial finite result, not a complete solution
of Erdős Problem #539 and not a prize claim.

— David Balsa <davidbp87@gmail.com>

Repository: https://github.com/davidbp87-droid/erdos-539-h14-upper-bounds
