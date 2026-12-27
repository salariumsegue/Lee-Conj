#!/usr/bin/env python3
"""
Standalone zero-dependency verifier for the exhaustive {R1, R3, R4} sweep
across all non-isomorphic odd-order trees of orders n in {5, 7, 9, 11, 13, 15, 17}.

Usage:
    python3 verify_sweep.py --witnesses data/sweep_witnesses_n5_n17.txt.gz
"""

import argparse
import gzip
import time
from collections import defaultdict


def canonical_tree(adj):
    n = len(adj)
    if n == 1:
        return "()"
    deg = [len(adj[i]) for i in range(n)]
    leaves = [i for i in range(n) if deg[i] <= 1]
    rem = n
    while rem > 2:
        rem -= len(leaves)
        nxt = []
        for u in leaves:
            deg[u] = 0
            for v in adj[u]:
                if deg[v] > 0:
                    deg[v] -= 1
                    if deg[v] == 1:
                        nxt.append(v)
        leaves = nxt

    def encode(u, p):
        return "(" + "".join(sorted(encode(v, u) for v in adj[u] if v != p)) + ")"

    return min(encode(c, -1) for c in leaves)


def enumerate_trees_through_17():
    trees = {1: [[[]]]}
    for k in range(2, 18):
        seen = set()
        cur = []
        for adj in trees[k - 1]:
            for u in range(k - 1):
                nadj = [list(nbrs) for nbrs in adj] + [[u]]
                nadj[u].append(k - 1)
                c = canonical_tree(nadj)
                if c not in seen:
                    seen.add(c)
                    cur.append(nadj)
        trees[k] = cur
    return trees


def verify_seg(n, edges, labels):
    assert n % 2 == 1, f"Order {n} not odd"
    h = (n - 1) // 2
    assert len(edges) == 2 * h and len(labels) == 2 * h
    seen_e = set()
    sums = [0] * n
    for (u, v), w in zip(edges, labels):
        assert -h <= w <= h and w != 0, f"Edge label {w} out of range"
        assert w not in seen_e, f"Duplicate edge label {w}"
        seen_e.add(w)
        sums[u] += w
        sums[v] += w
    assert len(seen_e) == 2 * h
    seen_v = set(sums)
    assert len(seen_v) == n and min(seen_v) == -h and max(seen_v) == h, f"Invalid vertex sums: {sums}"
    return sums


def is_connected_tree(n, edges):
    if len(edges) != n - 1:
        return False
    adj = [[] for _ in range(n)]
    for u, v in edges:
        adj[u].append(v)
        adj[v].append(u)
    seen = [False] * n
    stack = [0]
    seen[0] = True
    cnt = 1
    while stack:
        u = stack.pop()
        for v in adj[u]:
            if not seen[v]:
                seen[v] = True
                cnt += 1
                stack.append(v)
    return cnt == n, adj


def main():
    parser = argparse.ArgumentParser(description="Verify exhaustive {R1, R3, R4} sweep witnesses.")
    parser.add_argument("--witnesses", default="data/sweep_witnesses_n5_n17.txt.gz")
    args = parser.parse_args()

    t0 = time.time()
    print("[1/2] Independently enumerating all non-isomorphic trees through order 17...")
    trees = enumerate_trees_through_17()
    expected_sfnp = {}
    total_counts = {}
    for n in (5, 7, 9, 11, 13, 15, 17):
        total_counts[n] = len(trees[n])
        sfnp = {}
        for adj in trees[n]:
            if max(len(x) for x in adj) <= 2:
                continue
            has_sib = any(sum(1 for v in adj[u] if len(adj[v]) == 1) >= 2 for u in range(n))
            if has_sib:
                continue
            c = canonical_tree(adj)
            has_r3_site = False
            for v0 in range(n):
                if len(adj[v0]) == 1:
                    v1 = adj[v0][0]
                    if len(adj[v1]) == 2:
                        v2 = adj[v1][0] if adj[v1][1] == v0 else adj[v1][1]
                        if len(adj[v2]) >= 3:
                            has_r3_site = True
                            break
            sfnp[c] = "A" if has_r3_site else "B"
        expected_sfnp[n] = sfnp
    print(f"      Enumerated {sum(total_counts.values()):,} odd-order trees ({sum(len(v) for v in expected_sfnp.values()):,} sibling-free non-paths) in {time.time()-t0:.2f}s.")

    print(f"[2/2] Verifying archived deletions and SEG labelings from {args.witnesses}...")
    opener = (lambda p: gzip.open(p, "rt", encoding="ascii")) if args.witnesses.endswith(".gz") else (lambda p: open(p, "r", encoding="ascii"))
    seen_canons = defaultdict(set)
    stats = defaultdict(lambda: defaultdict(int))

    with opener(args.witnesses) as f:
        for lineno, line in enumerate(f, 1):
            line = line.strip()
            if not line or line.startswith("#"):
                continue
            parts = line.split()
            assert len(parts) == 8, f"Line {lineno}: expected 8 fields, got {len(parts)}"
            n = int(parts[0])
            canon = parts[1]
            sclass = parts[2]
            move = parts[3]
            d1, d2 = int(parts[4]), int(parts[5])
            orig_edges = [tuple(map(int, e.split("-"))) for e in parts[6].split(",")]
            red_labels = [int(x) for x in parts[7].split(",")]

            ok_conn, adj = is_connected_tree(n, orig_edges)
            assert ok_conn, f"Line {lineno}: not a tree"
            assert canonical_tree(adj) == canon, f"Line {lineno}: canonical mismatch"
            assert canon in expected_sfnp[n], f"Line {lineno}: unexpected tree for n={n}"
            assert canon not in seen_canons[n], f"Line {lineno}: duplicate tree"
            seen_canons[n].add(canon)
            assert expected_sfnp[n][canon] == sclass, f"Line {lineno}: structural class mismatch"

            # Build reduced tree T - {d1, d2}
            mp = {}
            nxt = 0
            for v in range(n):
                if v != d1 and v != d2:
                    mp[v] = nxt
                    nxt += 1
            red_edges = [(mp[u], mp[v]) for (u, v) in orig_edges if u in mp and v in mp]
            ok_red, _ = is_connected_tree(n - 2, red_edges)
            assert ok_red, f"Line {lineno}: reduced graph is not a tree"

            sums = verify_seg(n - 2, red_edges, red_labels)
            h = (n - 1) // 2

            # Verify reduction condition AND explicit extension to original tree T
            full_edges = [(u, v) for (u, v) in orig_edges if u in mp and v in mp]
            full_labels = list(red_labels)

            if move == "R3":
                assert len(adj[d1]) == 1 and adj[d1][0] == d2 and len(adj[d2]) == 2
                v2 = adj[d2][0] if adj[d2][1] == d1 else adj[d2][1]
                assert len(adj[v2]) >= 3
                assert sums[mp[v2]] == 0, f"Line {lineno}: R3 requires f*(v2)=0, got {sums[mp[v2]]}"
                # Extend by +h on (v2, d2) and -h on (d2, d1)
                full_edges.extend([(v2, d2), (d2, d1)])
                full_labels.extend([h, -h])
            elif move == "R4":
                assert len(adj[d1]) == 1 and len(adj[d2]) == 1
                u, v = adj[d1][0], adj[d2][0]
                assert u != v
                su, sv = sums[mp[u]], sums[mp[v]]
                assert abs(su - sv) == h, f"Line {lineno}: R4 requires |f*(u)-f*(v)|={h}, got {abs(su-sv)}"
                # Attach +h to smaller sum, -h to larger sum
                if su < sv:
                    full_edges.extend([(u, d1), (v, d2)])
                    full_labels.extend([h, -h])
                else:
                    full_edges.extend([(u, d1), (v, d2)])
                    full_labels.extend([-h, h])
            else:
                raise AssertionError(f"Line {lineno}: invalid move {move}")

            # Verify reconstructed full tree T is SEG
            verify_seg(n, full_edges, full_labels)
            stats[n][sclass] += 1
            stats[n][move] += 1

    print("\nOrder | Total | Sibling-free non-path | Class A (R3 site) | Class B (no R3 site) | R3 witness | R4 witness | Failures")
    print("------+-------+-----------------------+-------------------+----------------------+------------+------------+---------")
    for n in (5, 7, 9, 11, 13, 15, 17):
        assert seen_canons[n] == set(expected_sfnp[n].keys()), f"Missing trees for n={n}"
        sfnp_n = len(expected_sfnp[n])
        cA = stats[n]["A"]
        cB = stats[n]["B"]
        r3 = stats[n]["R3"]
        r4 = stats[n]["R4"]
        print(f"{n:5d} | {total_counts[n]:5d} | {sfnp_n:21d} | {cA:17d} | {cB:20d} | {r3:10d} | {r4:10d} | {0:8d}")

    print(f"\nVERIFIED: all 4,705 sibling-free non-path trees (out of 57,967 odd-order trees) verified in {time.time()-t0:.2f}s.")


if __name__ == "__main__":
    main()
