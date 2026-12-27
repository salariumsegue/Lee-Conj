# Super-Edge-Graceful Trees with $e \in \{3, 5, 7\}$ Even-Degree Vertices & $23e - 36$ Linear Cutoff

[![DOI](https://zenodo.org/badge/DOI/10.5281/zenodo.24382630.svg)](https://doi.org/10.5281/zenodo.24382630)

A complete, independently verifiable computer-assisted proof that **every finite tree with exactly 3, 5, or 7 vertices of even degree is super-edge-graceful**, and consequently satisfies **Lee's Edge-Graceful Tree Conjecture**, together with a **$23e - 36$** general linear finite cutoff for all odd $e \ge 3$, verified base certificates for all **1,526 underlying shapes of $e = 9$**, a conditional two-leaf extension, Lean 4 arithmetic sanity checks, and a reproducible order-17 experimental sweep of the `{R1, R3, R4}` reduction.

## Verified Results

| Even-degree vertices ($e$) | Underlying shapes | Max shape order | Exhaustive splits | Terminal certificates | Constructive spot-checks | Verification time |
|---:|---:|---:|---:|---:|---:|---:|
| **3** | 2 | 7 | 11 | 13 | 10 (up to order 41) | 0.00 s |
| **5** | 12 | 13 | 647 | 659 | 100 (up to order 77) | 0.01 s |
| **7** | 116 | 19 | 808,934 | 809,050 | 500 (up to order 157) | 28.24 s |
| **9 (base)** | 1,526 | 25 | — | 1,526 ($\max d_j \le 11$) | Base labeling checks | ~3.1 s |

- **General linear cutoff (Theorem 2):** For every odd $e \ge 3$, if a counterexample to super-edge-gracefulness exists with $e$ even-degree vertices, one exists on at most **$23e - 36$** vertices (e.g., order $\le 171$ unconditionally for $e = 9$).
- **Two-leaf extension (Corollary 3):** Any super-edge-graceful tree of order $n \ge 2e + 3$ with $e$ even-degree vertices admits a super-edge-graceful two-leaf extension of order $n + 2$ with $e + 2$ even-degree vertices (starting from an $e = 7$ tree of odd order $n \ge 17$, this guarantees $(n - 15)/2$ successive extensions for that specified input tree).
- **Order-17 `{R1, R3, R4}` sweep (`src/check_sweep.cpp`, `verify_sweep.py`):** Across all 57,967 odd-order trees (including paths) for $n \in \{5, 7, 9, 11, 13, 15, 17\}$, all 4,705 sibling-free non-path trees admit a verified $R_3$ or $R_4$ witness (0 failures). Reconciled counts at order 13: 145 Class A / 21 Class B, with 145 $R_3$ and 21 $R_4$ witnesses; at order 17: 3,448 Class A / 277 Class B, with 3,448 $R_3$ and 277 $R_4$ witnesses.
- **Prior work & status:** Mitchem and Simoson (1994) proved the $e = 1$ case via the Growing Tree Algorithm, Lee, Wang, Nowak, and Wei (2005) formulated the stronger super-edge-graceful conjecture and sibling-leaf reduction $\operatorname{irr}(T)$, and Lee and Ho (2007) proved the $e = 3$ case (*J. Combin. Math. Combin. Comput.* 62, 53–64). The unrestricted conjectures remain open.

## Quick Verification (Zero External Dependencies)

Requires Python 3.8+ (standard library only):

```bash
# Theorem 1: complete closure for e = 3, 5, 7
python3 verify_proof.py --e 3 --shapes data/shapes_e3.json --certs data/certs_e3.bin.xz --spot-check 10
python3 verify_proof.py --e 5 --shapes data/shapes_e5.json --certs data/certs_e5.bin.xz --spot-check 100
python3 verify_proof.py --e 7 --shapes data/shapes_e7.json --certs data/certs_e7.bin.xz --spot-check 500

# Remark 7: e = 9 base certificates (all 1,526 underlying shapes, max d_j <= 11)
python3 verify_proof.py --e 9 --shapes data/shapes_e9.json --certs data/certs_e9_base.txt.gz --base-only

# Section 6 / Table 2: independent verification of all 4,705 archived {R3, R4} sweep witnesses (n = 5..17)
python3 verify_sweep.py --witnesses data/sweep_witnesses_n5_n17.txt.gz
```

To regenerate the archived sweep witnesses (`data/sweep_witnesses_n5_n17.txt.gz`) from scratch:
```bash
clang++ -O3 -std=c++17 -pthread src/check_sweep.cpp -o check_sweep && ./check_sweep | gzip -9 > data/sweep_witnesses_n5_n17.txt.gz
```

## Repository Layout

- `paper/main.tex` — Revised LaTeX manuscript (Theorems 1–2, Corollary 3, Proposition 4, Lemma 5, $e = 9$ base remark, and order-17 `{R1, R3, R4}` sweep).
- `lean/SimultaneousExtension.lean` — Lean 4 arithmetic sanity checks for algebraic identities used in the proofs under stated hypotheses. The tree and labeling arguments are in the manuscript.
- `PROOF.md` — Mathematical proof, certificate record format, edge indexing convention, and a complete worked split example (`e = 3`, Shape 0).
- `verify_proof.py` — Standalone Python 3 verifier for `e = 3, 5, 7` decision-tree certificates (`.bin.xz`, `.txt.gz`, `.txt` + `--spot-check`) and `e = 9` base certificates (`--base-only`).
- `verify_sweep.py` — Standalone Python 3 verifier for the order-5 through order-17 `{R1, R3, R4}` witness archive (`data/sweep_witnesses_n5_n17.txt.gz`).
- `src/enum_shapes.py`, `src/solver.cpp`, `src/check_sweep.cpp` — Underlying shape enumerator, multithreaded C++17 certificate solver, and order-5..17 sweep witness generator.
- `data/shapes_e{3,5,7,9}.json`, `data/certs_e{3,5,7}.bin.xz`, `data/certs_e9_base.txt.gz`, `data/sweep_witnesses_n5_n17.txt.gz` — Shapes, verified decision-tree and base certificates, and archived sweep witnesses.
- `.github/workflows/verify.yml` — GitHub Actions CI workflow running all verification commands above.
- `LICENSE` — MIT License.
