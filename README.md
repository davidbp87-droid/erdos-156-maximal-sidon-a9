# Erdős #156 finite sequence: a(n) = 9 for 145 ≤ n ≤ 176 (conditional lower bound)

Let a(n) be the minimum size of a maximal (inclusion-maximal) Sidon subset
of {1,…,n}, where Sidon means all unordered pair sums a+b (a≤b) are distinct.
This is the finite sequence attached to Erdős problem 156 (OEIS A382397).
The asymptotic problem — maximal Sidon sets of size O(N^{1/3}) — was
reported solved in November 2026 (Howe–Huffman–Kohlmeyer–Kruer, Lean-checked);
nothing here bears on it. No prize is attached to #156.

## New here: the upper-bound witness

A0 = {103, 122, 131, 146, 149, 160, 172, 193, 209} is Sidon and blocks every
integer in [68, 243] (adding any of them destroys the Sidon property);
67 and 244 can be added, so the blocked interval has length exactly 176.
Translations of A0 are therefore maximal Sidon 9-sets in {1,…,n} for every
145 ≤ n ≤ 176 (e.g. {36,55,64,79,82,93,105,126,142} for n=176), so

    a(n) ≤ 9   for 145 ≤ n ≤ 176.

Found by simulated annealing (`anneal.c`, seed 8888; heuristic search only —
the witness is certified by `verify.py`, which shares no code with the search
and checks Sidon-ness and maximality directly from the definition for every
n in the range, with negative controls).

## Exactness is conditional on cited lower bounds

a(n) = 9 on 145 ≤ n ≤ 176 follows from the witness above together with:

- no maximal Sidon set of size ≤ 7 exists for n ≥ 102 (complete enumeration;
  longest blocked run for 7 marks is 101 — erdosproblemaday.com #156 report,
  Round 5, 11 Aug 2026, extending OEIS A382397), and
- no maximal Sidon set of size exactly 8 exists for n ≥ 145 (Felix Huber,
  *Saturated Sidon Sets in Consecutive Intervals: The Eight-Mark Threshold
  Is 144*, preprint Aug 2026, Zenodo 22957286; computer-assisted).

We did not rerun either lower-bound enumeration. If both cited results stand,
the exact table extends to a(n)=8 for 102 ≤ n ≤ 144 and a(n)=9 for
145 ≤ n ≤ 176. The unconditional content of this package is the witness and
a(n) ≤ 9 on 145 ≤ n ≤ 176. We found no earlier claim of a(145) or beyond in
searches on 23 Dec 2026 (erdosproblemaday #156 page/report, OEIS A382397
references, Huber card); this is a scoped search, not a priority proof.

## Reproduce

    python3 verify.py
    gcc -O3 -o anneal anneal.c -lm && ./anneal 8888 10000000   # search (optional)

Submitter: David Balsa <davidbp87@gmail.com>, 23 Dec 2026. AI-assisted
(Muse): search code, witness and verifier written and run by the agent;
no human verification claimed.


Correction (2026-12-24, review 1el9k6): the OEIS b-file of A382397 (Felix Huber, August 2026) already gives a(n)=9 for every n from 145 to 183. Our nine-mark set correctly gives a(n) <= 9 on 145<=n<=176, but the values are not new.
