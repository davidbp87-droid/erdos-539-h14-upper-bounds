#!/usr/bin/env python3
"""Independent standard-library verifier for the Erdős #539 package.

Recomputes Q(A) = {a/gcd(a,b) : a,b in A} directly from the integer sets
encoded by the exponent witnesses, checks the claimed quotient counts,
the monotonicity lower-bound arithmetic, and negative controls.
"""
import json
import math
import os
import sys

EXPECTED = {14: 11, 15: 12, 16: 12, 17: 13, 18: 13, 20: 14}


def quotients(A):
    return sorted({a // math.gcd(a, b) for a in A for b in A})


def main():
    here = os.path.dirname(os.path.abspath(__file__))
    with open(os.path.join(here, "witnesses.json")) as fh:
        witnesses = json.load(fh)

    ok = True
    for n_str, F in sorted(witnesses.items(), key=lambda kv: int(kv[0])):
        n = int(n_str)
        pts = [tuple(p) for p in F]
        assert len(pts) == n, (n, len(pts))
        assert len(set(pts)) == n, f"duplicate exponent vectors at n={n}"
        A = sorted(2 ** x * 3 ** y for x, y in pts)
        assert len(set(A)) == n
        Q = quotients(A)
        status = "OK" if len(Q) == EXPECTED[n] else "MISMATCH"
        if len(Q) != EXPECTED[n]:
            ok = False
        print(f"n={n}: |A|={len(A)} |Q(A)|={len(Q)} expected={EXPECTED[n]} {status}")
        print(f"  A = {A}")
        print(f"  Q(A) = {Q}")

    # Lower-bound arithmetic used in the README: h is nondecreasing
    # (deleting an element can only shrink Q), and the cited verified
    # values h(12)=h(13)=10 give h(n)>=10 for n>=12.  The witnesses give
    # the upper bounds; no exact value beyond n=13 is claimed.
    cited = {12: 10, 13: 10}
    for n in EXPECTED:
        assert cited[13] <= EXPECTED[n]
    print("lower-bound check: h(n) >= h(13) = 10 for n >= 13 (cited, monotone)")

    # Negative controls: perturbed / trivial sets must NOT meet the bounds.
    A14 = sorted(2 ** x * 3 ** y for x, y in witnesses["14"])
    controls = {
        "powers of two (14)": [2 ** i for i in range(14)],
        "1..14": list(range(1, 15)),
        "A14 with last element doubled": A14[:-1] + [2 * A14[-1]],
        "A14 with first element +1": [A14[0] + 1] + A14[1:],
    }
    for name, A in controls.items():
        q = len(quotients(A))
        rejected = q > EXPECTED[14]
        print(f"negative control {name}: |Q|={q} rejected={rejected}")
        assert rejected, name

    assert ok
    print("ALL CHECKS PASS")
    return 0


if __name__ == "__main__":
    sys.exit(main())
