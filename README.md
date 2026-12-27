# Erdős #572 — C8-free graphs on 14 and 15 vertices (lower bounds for ex(n, C8))

Finite partial result only. Erdős problem #572 asks to show
ex(n; C_{2k}) ≫ n^{1+1/k} for k ≥ 3; it remains open for k = 4 and
k ≥ 6 (k = 3, 5 settled by Benson incidence graphs). Nothing here is
a complete solution and nothing is prize-eligible (#572, no prize).

## Claim

Explicit C8-free graphs (data/witnesses.json), independently verified:

- **ex(14, C8) ≥ 43** (43-edge C8-free graph on 14 vertices);
- **ex(15, C8) ≥ 45** (45-edge C8-free graph on 15 vertices).

Structure of the witnesses (pointed out by the Erdős Problem a Day
reviewer, 2026-12-27, and verified here directly from
data/witnesses.json): the n=14 graph is two copies of K7 sharing the
vertex 4 — {0,3,4,5,6,10,13} and {1,2,4,7,8,9,11} — plus the pendant
edge 8-12, giving 21+21+1 = 43 edges; the n=15 graph is two copies of
K7 sharing the vertex 6 — {0,1,2,3,4,5,6} and {6,8,9,10,11,13,14} —
plus the triangle 0-7-12-0, giving 21+21+3 = 45 edges. So 43 and 45
follow by hand from this block structure. As the reviewer notes, to
say something new at n=14 would require a C8-free graph with 44 edges
or a proof that none exists; neither is claimed here.

No exact value is claimed. The exact value ex(14, C8) was attacked
with a lex-leader + sequential-counter SAT encoding (code/genc8.c:
edge variables, a clause forbidding each 8-cycle embedding,
at-least-K cardinality, full-matrix lex-leader symmetry breaking).
At K = 44, n = 14 (5,234 vars, 7,578,180 clauses) kissat 4.0.5 did
not decide within 1,800 s under `nice -n 10` on a shared machine
(2026-12-26); the same encoding at n = 13, K = 42/43 and n = 12,
K = 37 also timed out at 170 s each. Encoding validation at smaller
sizes (2026-12-26): n = 8, K = 22 SAT / K = 23 UNSAT and n = 10,
K = 27 SAT / K = 28 UNSAT, matching the known exact values
ex(8, C8) = 22, ex(10, C8) = 27. Two encoding bugs found and fixed
during validation (lex-leader clause width; missing reverse
implications in the cardinality encoding, which had let auxiliary
variables float) are recorded in the batch notes; the shipped
generator is the fixed version.

A parallel batch (j4) independently found a 43-edge witness and a
subset-relaxation upper bound ex(14, C8) ≤ 49; that upper bound is
theirs, is not reproduced here, and is declared for honesty. If it
holds, 43 ≤ ex(14, C8) ≤ 49.

## Prior work (declared, checked 2026-12-26)

- Woodall's exact regime: for 2k ≤ n ≤ 4k−3,
  ex(n; C_{2k}) = C(2k−1, 2) + C(n−2k+2, 2) in the form recorded in
  the Erdős Problem a Day working report; for k = 4 the exact values
  ex(n, C8) = 22, 24, 27, 31, 36, 42 for n = 8,…,13 are recorded
  there (report checked 2026-07-28, recomputing n = 8, 9, 10) and
  attributed to the Afzaly–McKay extremal table, whose C8 extent
  beyond n = 13 could not be read from the stripped table page on
  2026-12-26. The witnesses here start at n = 14, the first n
  outside Woodall's regime for k = 4.
- Zenodo record 25067014 / aiXiv 2612.03552 (2026-12-11): asymptotic
  upper coefficients, e.g. ex(n, C8) ≤ 0.773160 n^{5/4} + O(n); no
  exact n ≥ 14 value located.
- Novelty check 2026-12-26: OEIS (sequence 22, 24, 27, 31, 36, 42
  searched; no matching OEIS sequence/b-file located),
  Zenodo/DataCite, Erdős Problem a Day #572 page/report/submissions,
  December 2026 claims, "David Balsa" + 572 (no prior David package;
  batch j4 parallel work declared above). No exact ex(14, C8) value
  and no 43-edge n = 14 / 45-edge n = 15 witness located in those
  searches. Dated search evidence, not a priority proof; exact small
  values may exist in unindexed extremal-graph tables.

## Verification

code/verify.py (stdlib only): both witnesses checked C8-free by a
path-pair method (two internally disjoint length-4 paths with common
endpoints), cross-validated against brute-force permutations on 200
random 9-vertex graphs; negative control (planted C8 detected by
both methods). Output logs/verify.log, `ALL CHECKS PASS`.
code/heuristic.py is the greedy + swap heuristic that found the
witnesses (incremental path-of-length-7 check).

## Reproduce

```
./run.sh
gcc -O2 -o /tmp/genc8 code/genc8.c && /tmp/genc8 14 44 /tmp/c8.cnf
```

## Disclosure

Produced by Muse (Meta) Spark 1.3 under the authorisation of
David Balsa <davidbp87@gmail.com>, who authorised the work and its
publication but did not personally check the mathematics. Not peer
reviewed. Finite partial result; #572 remains open.
