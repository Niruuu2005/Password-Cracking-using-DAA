# Problem Statement Alignment

## Original problem statement
**7. Secure Password Cracking Simulation (Ethical Hacking)**

Simulate password cracking with constraints:
- Password follows certain rules
- Must minimize attempts
- Detect if optimal cracking is feasible

Tasks:
1. Generate combinations -> Backtracking
2. Optimize search -> Branch & Bound
3. Analyze complexity -> Exponential vs Polynomial
4. Classify problem -> NP-Complete discussion
5. Improve using heuristics -> Compare strategies

Coverage:
- Backtracking
- Branch & Bound
- NP

## Does the original code fully satisfy it?
Not fully.

### What the original code did satisfy
- password rule validation
- backtracking generation
- heuristic-guided search
- branch and bound ranking
- practical comparison of strategies

### What it did not fully satisfy
- it improved attempts, but did not prove global optimality
- it estimated feasibility using top-K, but did not formally prove optimal cracking feasibility
- it did not include explicit complexity analysis
- it did not include a proper NP / NP-complete discussion

## Better framing used in this repository
This repository frames the project as an **educational constrained search simulator** with:
- implementation of Backtracking
- implementation of Branch and Bound
- heuristic comparison
- feasibility estimation using top-K search
- explicit documentation on complexity
- careful NP-style discussion

## Recommended project statement
Design a web-based educational simulator that explores constrained password search using Backtracking, Branch and Bound, and heuristic ordering. The system should generate valid combinations, compare search strategies, estimate whether the target password is likely to be discovered within top-K guesses, and explain why the search remains exponential in the worst case.

## Honest academic wording
Use this wording in reports and presentations:

> The project attempts to reduce the number of guesses using heuristic ordering and branch pruning. It does not claim a formal globally optimal cracking proof. Instead, it demonstrates practical improvements in search efficiency and analyzes the problem as a constrained combinatorial search task.
