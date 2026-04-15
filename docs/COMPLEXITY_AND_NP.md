# Complexity and NP Discussion

## 1. Complexity analysis

### Backtracking
If the charset size is `C` and the password length is `L`, then the naive upper bound on the search space is:

`C^L`

That means the worst-case time complexity is **exponential**.

### Heuristic backtracking
Heuristics change the order in which branches are explored. This can reduce the number of attempts needed to reach the target in practice, but it does **not** change the worst-case complexity class. Worst case remains exponential.

### Branch and Bound
Branch and Bound uses an optimistic upper bound to stop exploring branches that cannot beat the current best candidates. This often improves practical performance, but the worst-case class is still exponential because pruning may be weak or ineffective on some inputs.

### Polynomial vs exponential
A polynomial-time algorithm grows like `n`, `n^2`, or `n^3`.
An exponential-time algorithm grows like `2^n`, `3^n`, or `C^L`.
This simulator belongs to the exponential side because it explores combinatorial possibilities.

## 2. NP-style discussion
The implemented system is a **search problem** with constraints. It resembles a **constraint satisfaction** or **combinatorial search** problem.

A careful academic position is:
- the current implementation is not a formal NP-complete proof
- it is acceptable to discuss related decision versions
- a decision version could be phrased as:
  - does there exist a valid password with score at least `S` that satisfies all rules?

Such a decision-style reformulation fits better into NP discussion than the raw simulation itself.

## 3. What to say in a report
Use this wording:

> The password cracking simulation is a constrained combinatorial search problem. Backtracking and Branch and Bound are used to explore and prune the search space. Heuristics improve practical efficiency, but the worst-case time complexity remains exponential. The implementation supports an NP-style discussion through decision-problem reformulation, although the simulator itself is not a formal NP-completeness proof.

## 4. What not to claim
Do **not** claim:
- the app solves an NP-complete problem directly
- the app proves global minimum attempts
- the app guarantees polynomial-time cracking

That would be academically sloppy, which humans often market as confidence.
