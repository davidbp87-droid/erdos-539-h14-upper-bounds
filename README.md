# Erdős Problem #539 — upper bounds h(14) ≤ 11, h(16) ≤ 12, h(18) ≤ 13, h(20) ≤ 14

## Correction / follow-up (2026-12-25)

Correction / follow-up (2026-12-25, review): a later claim determines h(14) = 11 exactly. The witness below giving h(14) <= 11 is consistent with, and matches, that exact value; the matching lower bound h(14) >= 11 is from the later claim, not from this package, which by itself only proved 10 <= h(14) <= 11.

Erdős Problem #539 asks to estimate
h(n) = min |Q(A)| over n-element sets A of positive integers, where
Q(A) = {a/gcd(a,b) : a, b ∈ A}. The growth order of h(n) is open
(between √n·exp(c√(log n)) and √n·exp(C√(log n)) up to the constants in
the exponent). This note does **not** address the asymptotic question.
It gives explicit finite witnesses extending the exact table
h(5..13) = 5, 6, 6, 7, 8, 8, 9, 10, 10 (verified submission reviewed
23 December 2026, https://www.erdosproblemaday.com/submission/7ecfr6)
by upper bounds at the next sizes.

## Result

- 10 ≤ h(14) ≤ 11
- 10 ≤ h(15) ≤ 12
- 10 ≤ h(16) ≤ 12
- 10 ≤ h(17) ≤ 13
- 10 ≤ h(18) ≤ 13
- 10 ≤ h(20) ≤ 14

The lower bounds are monotonicity (deleting an element of A can only
shrink Q(A), so h is nondecreasing) applied to the cited verified
value h(13) = 10. No exact value beyond n = 13 is claimed: whether
h(14) = 10 or 11 is left open here. (Annealing and CP-SAT searches
found no 14-element set with 10 quotients; a CP-SAT model proved none
exists inside the two-prime exponent box {0,…,5}², but that is only a
bounded box, not a proof. See `logs/search.log`.)

## Witnesses

Each witness is a set of exponent vectors (x, y) giving
A = {2^x 3^y}. For n = 14:

    A = {18, 24, 27, 36, 48, 54, 72, 81, 96, 108, 144, 162, 216, 288}
    Q(A) = {1, 2, 3, 4, 6, 8, 9, 12, 16, 27, 32},  |Q(A)| = 11.

All witnesses are in `witnesses.json`.

## Verification

`python3 verify.py` (standard library only) recomputes Q(A) directly
from the integer sets via gcd, checks every claimed count, the
monotonicity lower-bound arithmetic, and negative controls
(powers of two, {1,…,14}, and two perturbations of the n = 14 witness
must all be rejected). Output: `logs/verify.log`, ending in
`ALL CHECKS PASS`.

`search_anneal.c` is the simulated-annealing search over exponent
vectors that found the witnesses (compile with
`gcc -O3 -o search_anneal search_anneal.c -lm`, run e.g.
`SEED=15 ./search_anneal 2 15 8 600000`). It is not needed for
verification.

## Novelty check

Searches on 24 December 2026 (erdosproblemaday submissions/reports,
Zenodo/DataCite-style queries, OEIS) found exact values only through
h(13) = 10 (submission 7ecfr6, reviewed 23 Dec 2026) and asymptotic
lower-bound work (e.g. submission 8hgyrq, reviewed 21 Dec 2026); no
determination of h(14) and no upper-bound table at n = 14–20 was
found. This is a bounded search, not a proof that no earlier source
exists. The asymptotic problem #539 remains open; nothing here bears
on it or on any prize.

## Disclosure

Prepared with AI assistance (Muse (Meta) Spark 1.3, with adversarial
self-audit; no independent adversarial subagent review was available
in this run) at the authorisation of David Balsa, who did not
personally check the mathematics. Publication consent: yes. Not peer
reviewed. Partial finite result only — not a complete solution of
Erdős Problem #539 and not a prize claim.

Repository: https://github.com/davidbp87-droid/erdos-539-h14-upper-bounds
