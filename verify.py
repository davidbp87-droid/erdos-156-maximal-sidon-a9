#!/usr/bin/env python3
"""Direct-definition verifier (no shared code with the search).

Witness: A0 = [103,122,131,146,149,160,172,193,209] is Sidon (all
unordered pair sums a+b, a<=b, distinct) and every integer x in
[68,243] \\ A0 is blocked (A0 + {x} is not Sidon); 67 and 244 are not
blocked.  Hence translations of A0 are maximal Sidon 9-sets in
{1,...,n} for every 145 <= n <= 176, so a(n) <= 9 there, where a(n)
is the minimum size of a maximal Sidon subset of {1,...,n}
(finite sequence attached to Erdos problem 156, OEIS A382397).
"""
A0 = [103, 122, 131, 146, 149, 160, 172, 193, 209]
LO, HI = 68, 243

def is_sidon(B):
    sums = [a + b for i, a in enumerate(B) for b in B[i:]]
    return len(set(sums)) == len(sums)

def is_maximal(B, n):
    if not is_sidon(B):
        return False
    S = set(B)
    return all(not is_sidon(sorted(B + [x])) for x in range(1, n + 1) if x not in S)

def main():
    assert is_sidon(A0)
    for x in range(LO, HI + 1):
        if x not in A0:
            assert not is_sidon(sorted(A0 + [x])), f"x={x} not blocked"
    print(f"A0={A0} Sidon; every x in [{LO},{HI}]\\A0 blocked: OK")
    assert is_sidon(sorted(A0 + [LO - 1])) and is_sidon(sorted(A0 + [HI + 1]))
    print(f"sharp: {LO-1} and {HI+1} can be added")
    for n in range(145, 177):
        found = None
        for s in range(-300, 301):
            B = [a + s for a in A0]
            if min(B) >= 1 and max(B) <= n and LO + s <= 1 and HI + s >= n:
                found = B
                break
        assert found is not None, n
        assert is_maximal(found, n), (n, found)
        print(f"n={n}: maximal 9-set {found} OK")
    assert not is_sidon([1, 2, 3, 4])
    assert not is_maximal([36, 55, 64, 79, 82, 93, 105, 126], 176)
    print("negative controls rejected: OK")
    print("ALL CHECKS PASS: a(n) <= 9 for 145 <= n <= 176")

if __name__ == "__main__":
    main()
