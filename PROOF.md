# Proof Details, Certificate Format, and Worked Split

This document summarizes the mathematical proof in `paper/main.tex` and documents the certificate formats, concrete-tree edge indexing convention, and a complete worked split example for independent auditing.

## 1. Structural Reduction and Underlying Shapes (Proposition 4)

Removing sibling-leaf pairs (the irreducible reduction $\operatorname{irr}(T)$ of Lee–Wang–Nowak–Wei (2005), whose reverse preserves super-edge-gracefulness by Mitchem and Simoson's Growing Tree Algorithm (1994)) and contracting chains of leaf-bearing degree-$3$ vertices reduces any tree $T$ with $e \ge 3$ even-degree vertices to an **underlying tree shape** $T_0$ satisfying
$$
2 \le |I(T_0)| \le 2e - 2 \qquad \text{and} \qquad |V(T_0)| \le 3e - 2.
$$
Every tree with $e$ even-degree vertices is recovered from some $T_0$ by choosing chain lengths $(m_0, \dots, m_{r-1}) \in \mathbb{Z}_{\ge 0}^r$ on the $r = |I(T_0)| - 1$ internal edges of $T_0$ and restoring sibling-leaf pairs.

## 2. Simultaneous Chain-Extension Lemma (Lemma 5)

Given an SEG tree $T$ of odd order $n = 2h + 1$ rooted at $R$, orient each edge $e_j = (p_j, c_j)$ from parent $p_j$ to child $c_j$, and set $\Delta_j = f^*(c_j) - f(p_j, c_j)$ and $d_j = |\Delta_j|$. For an active subset $S \subseteq O$ with chain lengths $m_j > 0$ and total $M = \sum_{j \in S} m_j$, if $m_j \ge 2$ for every $j \in S$ with $d_j > 0$ and there exist pairwise disjoint pairs $(x_j, x_j + d_j) \subseteq \{1, \dots, M\}$ for all $j \in S$ with $d_j > 0$, then simultaneously inserting a chain $p_j - v_1 - \dots - v_{m_j} - c_j$ (with spine edges $e_k = (v_k, v_{k+1})$ for $1 \le k \le m_j - 1$, $e_{m_j} = (v_{m_j}, c_j)$, and pendant leaf edges $w_k = (v_k, \ell_k)$ for $1 \le k \le m_j$, keeping $f(p_j, v_1) = f(p_j, c_j) = a$) yields an SEG labeling of the extended tree.

In the boundary case $m_j = 2$, $d_j > 0$, there are no intermediate magnitudes $u_k^{(j)}$: setting $(e_1, e_2) = (\sigma t_2^{(j)}, \sigma t_1^{(j)})$ and $(w_1, w_2) = (-\sigma t_1^{(j)}, -\sigma t_2^{(j)})$ with $\sigma = \operatorname{sgn}(\Delta_j)$ gives $f^*(v_1) = a + \sigma(t_2^{(j)} - t_1^{(j)}) = f^*(c_j)$, $f^*(v_2) = \sigma t_1^{(j)}$, $f^*_{\text{new}}(c_j) = \Delta_j + \sigma t_1^{(j)} = \sigma t_2^{(j)}$, and leaf sums $-\sigma t_1^{(j)}, -\sigma t_2^{(j)}$.

**Block Condition (Remark 6):** If $m_j \ge d_j + 1$ for every $j \in S$, partitioning $\{1, \dots, M\}$ into contiguous blocks of length $m_j$ automatically yields the required disjoint pairs.

## 3. Exhaustive Case-Split Certificates (Theorem 1)

For each underlying shape $T_0$ with $r$ internal edges, a finite binary decision tree covers $\mathbb{Z}_{\ge 0}^r$:
- **Root state:** every internal edge $i \in \{0, \dots, r-1\}$ is $\mathrm{OPEN}(1)$, representing $m_i \in \{0\} \cup [1, \infty) = \mathbb{Z}_{\ge 0}$.
- **Split node** on edge $i$ in state $\mathrm{OPEN}(L)$: partitions $\{0\} \cup [L, \infty)$ into **Left** $\mathrm{FIXED}(L)$ ($m_i = L$, absorbed into the concrete tree) and **Right** $\mathrm{OPEN}(L+1)$ ($m_i \in \{0\} \cup [L+1, \infty)$).
- **Terminal leaf:** provides a root $R$ and signed edge labeling $f$ of the concrete tree $T$ such that $f$ is SEG and $d_j \le L_j - 1$ for every remaining open edge $j$, covering its entire orthant by the Block Condition.

## 4. Linear Cutoff (Theorem 2) and Two-Leaf Extension (Corollary 3)

- **Theorem 2 ($23e - 36$):** For any minimal counterexample $T$ with $e \ge 3$ even-degree vertices, absorbing all length-$1$ chains into $T_0$ gives $T_1$ of order $n_1 \le 7e - 8 - 2k$ with $k \le 2e - 3$ remaining chains of length $m_j \ge 2$. Sorting $d_1 \ge \dots \ge d_k$ gives $d_j \le n_1 - 1 - \lfloor (j-1)/2 \rfloor$, and greedy pair packing in $\{1, \dots, M\}$ succeeds whenever $M \ge n_1 + \lceil 7(k-1)/2 \rceil$. Hence $2M \le 2n_1 + 7k - 9$ when $k = 2e - 3$ (odd) and $2M \le 2n_1 + 7k - 8$ for $k \le 2e - 4$, giving $|V(T)| = n_1 + 2M \le 23e - 36$.
- **Corollary 3:** For any specified SEG tree $T$ of order $n = 2h + 1 \ge 2e + 3$ with $e$ even-degree vertices, the $h \ge e + 1$ disjoint pairs $(-h, 1), \dots, (-1, h)$ include at least one pair of odd-degree vertices $u, v$. Attaching leaves to $u, v$ with edge labels $\pm(h+1)$ yields an SEG tree of order $n + 2$ with $e + 2$ even-degree vertices.

---

## 5. Certificate Record Formats and Edge Indexing

### 5.1 Shape JSON (`data/shapes_e{3,5,7,9}.json`)
Each entry in the JSON array describes one underlying shape $T_0$:
- `n`: number of vertices in $T_0$ (labeled `0 .. n-1`).
- `m`: number of internal vertices (`0 .. m-1`), with `internal_edges` listing the $r = m - 1$ internal edges `(u, v)` in canonical order `0 .. r-1`.
- `leaf_edges`: list of `(u, leaf)` pairs attaching the pendant leaves `m .. n-1` of $T_0$.

### 5.2 Concrete Tree Construction & Edge Indexing (`build_concrete_tree`)
Given a shape $T_0$ and a state vector `state[0..r-1]` where `state[i] = L > 0` means internal edge `i` is `FIXED(L)` and `state[i] = -L < 0` means internal edge `i` is `OPEN(L)`, `verify_proof.py` constructs the concrete tree deterministically as follows:
1. Start with vertex counter `next_v = shape["n"]` and empty lists `edges = []`, `open_info = []`.
2. Iterate over `i = 0, 1, ..., r - 1` for `(u, v) = internal_edges[i]`:
   - If `state[i] < 0` (`OPEN(L)` with `L = -state[i]`): append `(u, v)` to `edges` at index `eidx = len(edges) - 1`, and record `(eidx, L)` in `open_info`.
   - If `state[i] > 0` (`FIXED(L)` with `L = state[i]`): insert $L$ leaf-bearing degree-$3$ vertices along `(u, v)` sequentially. Starting from `prev = u`, for `k = 0, ..., L - 1`:
     - allocate spine vertex `sv = next_v`, leaf vertex `lv = next_v + 1`, increment `next_v += 2`;
     - append spine edge `(prev, sv)` to `edges`;
     - append pendant leaf edge `(sv, lv)` to `edges`;
     - set `prev = sv`.
     - After the loop, append closing spine edge `(prev, v)` to `edges`.
3. Finally, append all original `leaf_edges` `(u, leaf)` of $T_0$ to `edges` in their JSON order.

Every terminal leaf certificate stores its signed edge labels `labels[0 .. len(edges)-1]` in **this exact `edges` order**. Notice that fixing an edge `i` at length `L` replaces the single edge `(u, v)` in place with $2L + 1$ edges (`L` spine-entry/leaf pairs plus the final closing edge), shifting subsequent edge indices accordingly while preserving the deterministic order of all remaining edges.

### 5.3 Binary Decision-Tree Certificate Format (`data/certs_e{3,5,7}.bin.xz`)
Compressed with LZMA (`.xz`), starting with the 4-byte magic header `SEGB`, followed by a uint32 shape count `num_shapes`. For each shape:
- `shape_id` (uint32), `num_nodes` (uint32).
- `num_nodes` records (`node_id = 0 .. num_nodes - 1`), each starting with a 1-byte tag:
  - `tag == 0` (**Split node `S`**): `orig_id` (uint8, internal edge index $i$), `split_val` (uint8, $L$), `lid` (uint32, left child `FIXED(L)`), `rid` (uint32, right child `OPEN(L+1)`).
  - `tag == 1` (**Leaf node `L`**): `root` (uint8, root vertex $R$), `n_edges` (uint8), followed by `n_edges` signed 8-bit integers (`int8`) giving `labels[0 .. n_edges-1]`.

### 5.4 Base Certificate Text Format (`data/certs_e9_base.txt.gz`)
Gzip-compressed UTF-8 text, one line per underlying shape of $e = 9$:
```text
SHAPE <shape_id> <root> <max_d> <label_0>,<label_1>,...,<label_{q-1}>
```
where `labels` are in `internal_edges + leaf_edges` order (all internal edges `OPEN`, no fixed chains) and `verify_proof.py --e 9 --shapes data/shapes_e9.json --certs data/certs_e9_base.txt.gz --base-only` checks that every shape's labeling is SEG and verifies `max d_j <= max_d` across all internal edges.

### 5.5 Sweep Witness Format (`data/sweep_witnesses_n5_n17.txt.gz`)
Gzip-compressed UTF-8 text with header comments (`#`) followed by one line per sibling-free non-path tree for $n \in \{5, 7, 9, 11, 13, 15, 17\}$:
```text
<n> <tree_idx> <class:A|B> <move:R3|R4> <del_v1> <del_v2> <red_edge_u-v:label,...>
```
Verified independently by `verify_sweep.py`, which re-enumerates all 57,967 odd-order trees, checks structural Class A/B, checks every reduced SEG labeling, and reconstructs and verifies the extended SEG labeling on the original tree $T$.

---

## 6. Worked Split Example (`e = 3`, Shape 0)

In `data/shapes_e3.json`, **Shape 0** is the 5-vertex path $P_5$ represented with $n = 5$, $m = 3$ internal vertices `{0, 1, 2}`, $r = 2$ internal edges `[(0, 1), (0, 2)]`, and 2 leaf edges `[(1, 3), (2, 4)]`.

In `data/certs_e3.bin.xz`, the decision tree for Shape 0 starts at root `node 0` with state `[-1, -1]` (both internal edges in `OPEN(1)`):
1. **`node 0` (Split):** `('S', orig_id=0, split_val=1, lid=1, rid=4)`.
   - Edge `0` `(0, 1)` is in `OPEN(1)` ($m_0 \in \{0\} \cup [1, \infty)$).
   - Left child `node 1` fixes edge `0` to `FIXED(1)` (`state = [1, -1]`).
   - Right child `node 4` advances edge `0` to `OPEN(2)` (`state = [-2, -1]`).
2. **`node 1` (Split):** `('S', orig_id=1, split_val=1, lid=2, rid=3)`.
   - Edge `1` `(0, 2)` is in `OPEN(1)`.
   - Left child `node 2` has `state = [1, 1]` (both internal edges `FIXED(1)`).
   - Right child `node 3` has `state = [1, -2]` (edge `0` `FIXED(1)`, edge `1` `OPEN(2)`).
3. **`node 2` (Terminal Leaf, `state = [1, 1]`):**
   - `build_concrete_tree` inserts spine/leaf pair `(5, 6)` on edge `0` `(0, 1)` and `(7, 8)` on edge `1` `(0, 2)`, yielding $9$ vertices and $8$ edges in exact index order:
     `(0,5), (5,6), (5,1), (0,7), (7,8), (7,2), (1,3), (2,4)`.
   - Certificate record: `root = 0`, `labels = (-4, 1, -1, 4, 3, -3, -2, 2)`.
   - Induced vertex sums: $f^*(0)=0, f^*(1)=-3, f^*(2)=-1, f^*(3)=-2, f^*(4)=2, f^*(5)=-4, f^*(6)=1, f^*(7)=4, f^*(8)=3$ — a bijection onto $\{0, \pm 1, \dots, \pm 4\}$. No open edges remain.
4. **`node 3` (Terminal Leaf, `state = [1, -2]`):**
   - `build_concrete_tree` inserts `(5, 6)` on edge `0` `(0, 1)` and keeps edge `1` `(0, 2)` open at index `eidx = 3` (`open_info = [(3, 2)]`), yielding $7$ vertices and $6$ edges:
     `0:(0,5), 1:(5,6), 2:(5,1), 3:(0,2), 4:(1,3), 5:(2,4)`.
   - Certificate record: `root = 0`, `labels = (-2, -3, 3, 2, -1, 1)`.
   - Induced vertex sums: $f^*(0)=0, f^*(1)=2, f^*(2)=3, f^*(3)=-1, f^*(4)=1, f^*(5)=-2, f^*(6)=-3$ (bijection onto $\{0, \pm 1, \pm 2, \pm 3\}$).
   - Extension check on open edge `eidx = 3` `(0, 2)` (oriented parent `0` $\to$ child `2` from `root = 0`):
     $$d = |f^*(2) - f(0, 2)| = |3 - 2| = 1 \le L - 1 = 2 - 1 = 1.$$
   - By Remark 6 (Block Condition), this single leaf certifies every chain length $m_1 \in \{0\} \cup [2, \infty)$ with $m_0 = 1$.
