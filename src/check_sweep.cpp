#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <mutex>
#include <sstream>
#include <string>
#include <thread>
#include <tuple>
#include <unordered_set>
#include <vector>

using namespace std;

struct RNG {
    uint64_t s;
    RNG(uint64_t seed) : s(seed ? seed : 88172645463325252ULL) {}
    inline uint64_t next() {
        uint64_t x = s;
        x ^= x >> 12; x ^= x << 25; x ^= x >> 27;
        s = x;
        return x * 2685821657736338717ULL;
    }
    inline int randint(int n) { return (int)(next() % (uint64_t)n); }
    inline double rand01() { return (next() >> 11) * (1.0 / 9007199254740992.0); }
};

string ahu_encode(const vector<vector<int>> &adj, int u, int p) {
    vector<string> subs;
    for (int v : adj[u]) if (v != p) subs.push_back(ahu_encode(adj, v, u));
    sort(subs.begin(), subs.end());
    string res = "(";
    for (auto &s : subs) res += s;
    res += ")";
    return res;
}

string canonical_tree(const vector<vector<int>> &adj) {
    int n = (int)adj.size();
    if (n == 1) return "()";
    vector<int> deg(n);
    vector<int> leaves;
    for (int i = 0; i < n; ++i) {
        deg[i] = (int)adj[i].size();
        if (deg[i] <= 1) leaves.push_back(i);
    }
    int rem = n;
    while (rem > 2) {
        rem -= (int)leaves.size();
        vector<int> nxt;
        for (int u : leaves) {
            deg[u] = 0;
            for (int v : adj[u]) {
                if (deg[v] > 0 && --deg[v] == 1) nxt.push_back(v);
            }
        }
        leaves = std::move(nxt);
    }
    string best = ahu_encode(adj, leaves[0], -1);
    if (leaves.size() == 2) {
        string s2 = ahu_encode(adj, leaves[1], -1);
        if (s2 < best) best = s2;
    }
    return best;
}

bool find_seg_cond(int n, const vector<pair<int, int>> &edges,
                   int cond_type, int v1, int v2, int target,
                   RNG &rng, int max_restarts, int steps,
                   vector<int> &out_labels) {
    int h = (n - 1) / 2, E = 2 * h;
    const int OFF = 300;
    int cnt[2 * OFF + 1] = {0};
    vector<int> labels(E), sums(n);
    auto pen_out = [&](int s) { return (s < -h) ? (-h - s) * 3 : (s > h ? (s - h) * 3 : 0); };
    auto cond_cost = [&](const vector<int> &sm) {
        return (cond_type == 0) ? abs(sm[v1]) : abs(abs(sm[v1] - sm[v2]) - target);
    };
    for (int r = 0; r < max_restarts; ++r) {
        int idx = 0;
        for (int x = 1; x <= h; ++x) { labels[idx++] = x; labels[idx++] = -x; }
        for (int i = E - 1; i > 0; --i) swap(labels[i], labels[rng.randint(i + 1)]);
        fill(sums.begin(), sums.end(), 0);
        for (int i = 0; i < E; ++i) { sums[edges[i].first] += labels[i]; sums[edges[i].second] += labels[i]; }
        int seg = 0;
        for (int i = 0; i < n; ++i) {
            int s = sums[i];
            if (s >= -h && s <= h) { if (cnt[s + OFF] > 0) seg += 4; cnt[s + OFF]++; }
            else { seg += pen_out(s) + 4; cnt[s + OFF]++; }
        }
        int cc = cond_cost(sums);
        if (seg == 0 && cc == 0) {
            for (int i = 0; i < n; ++i) cnt[sums[i] + OFF] = 0;
            out_labels = labels;
            return true;
        }
        double temp = 3.0, alpha = pow(0.05 / 3.0, 1.0 / steps);
        for (int st = 0; st < steps; ++st) {
            int a = rng.randint(E), b = rng.randint(E - 1); if (b >= a) b++;
            int la = labels[a], lb = labels[b], diff = lb - la;
            int vs[4] = {edges[a].first, edges[a].second, edges[b].first, edges[b].second};
            int dv[4] = {diff, diff, -diff, -diff};
            int nv = 0, uv[4], udv[4];
            for (int t = 0; t < 4; ++t) {
                bool m = false;
                for (int j = 0; j < nv; ++j) if (uv[j] == vs[t]) { udv[j] += dv[t]; m = true; break; }
                if (!m) { uv[nv] = vs[t]; udv[nv] = dv[t]; nv++; }
            }
            int nseg = seg;
            for (int j = 0; j < nv; ++j) {
                if (!udv[j]) continue;
                int s = sums[uv[j]]; cnt[s + OFF]--;
                if (s >= -h && s <= h) { if (cnt[s + OFF] > 0) nseg -= 4; } else nseg -= (pen_out(s) + 4);
            }
            for (int j = 0; j < nv; ++j) {
                if (!udv[j]) continue;
                int s = sums[uv[j]] + udv[j];
                if (s >= -h && s <= h) { if (cnt[s + OFF] > 0) nseg += 4; } else nseg += (pen_out(s) + 4);
                cnt[s + OFF]++;
            }
            for (int j = 0; j < nv; ++j) sums[uv[j]] += udv[j];
            int ncc = cond_cost(sums);
            int delta = (nseg * 2 + ncc) - (seg * 2 + cc);
            if (delta <= 0 || rng.rand01() < exp(-delta / temp)) {
                labels[a] = lb; labels[b] = la; seg = nseg; cc = ncc;
                if (seg == 0 && cc == 0) {
                    for (int i = 0; i < n; ++i) cnt[sums[i] + OFF] = 0;
                    out_labels = labels;
                    return true;
                }
            } else {
                for (int j = 0; j < nv; ++j) sums[uv[j]] -= udv[j];
                for (int j = 0; j < nv; ++j) {
                    if (!udv[j]) continue;
                    cnt[sums[uv[j]] + udv[j] + OFF]--; cnt[sums[uv[j]] + OFF]++;
                }
            }
            temp *= alpha;
        }
        for (int i = 0; i < n; ++i) cnt[sums[i] + OFF] = 0;
    }
    return false;
}

struct TreeItem {
    string canon;
    vector<pair<int, int>> edges;
};

struct Witness {
    int n;
    string canon;
    char struct_class; // 'A' = has deg>=3 pendant-P2 site, 'B' = no such site
    string move;       // "R3", "R4", or "FAIL"
    int d1, d2;
    vector<pair<int, int>> orig_edges;
    vector<int> red_labels;
};

int main(int argc, char **argv) {
    string out_path = "data/sweep_witnesses_n5_n17.txt";
    if (argc >= 2) out_path = argv[1];

    auto t0 = chrono::steady_clock::now();
    // Generate all non-isomorphic unrooted trees up to order 17
    // (Note: for order 17 we generate up to order 14 and extend to 17 for sibling-free,
    //  or we can generate all unrooted trees up to 17 directly -- 48,629 takes ~1.5s!)
    vector<vector<vector<vector<int>>>> trees(18);
    trees[1] = {{{}}};
    for (int k = 2; k <= 17; ++k) {
        unordered_set<string> seen;
        for (const auto &adj : trees[k - 1]) {
            for (int u = 0; u < k - 1; ++u) {
                auto nadj = adj;
                nadj.push_back({u});
                nadj[u].push_back(k - 1);
                string c = canonical_tree(nadj);
                if (seen.insert(c).second) trees[k].push_back(std::move(nadj));
            }
        }
    }

    auto dt_enum = chrono::duration<double>(chrono::steady_clock::now() - t0).count();
    cout << "Enumerated all unrooted trees through order 17 in " << dt_enum << "s.\n";

    ofstream fout(out_path);
    fout << "# Exhaustive {R1, R3, R4} sweep witnesses for all sibling-free non-path odd-order trees (n = 5..17)\n";
    fout << "# Format: n canon struct_class move del1 del2 orig_edges reduced_labels\n";

    int grand_total_trees = 0;
    int grand_sfnp = 0;

    for (int n : {5, 7, 9, 11, 13, 15, 17}) {
        int total_trees = (int)trees[n].size();
        grand_total_trees += total_trees;

        vector<TreeItem> sfnp;
        for (const auto &adj : trees[n]) {
            int max_deg = 0;
            bool has_sib = false;
            for (int u = 0; u < n; ++u) {
                int d = (int)adj[u].size();
                if (d > max_deg) max_deg = d;
                int leaf_nbrs = 0;
                for (int v : adj[u]) if (adj[v].size() == 1) leaf_nbrs++;
                if (leaf_nbrs >= 2) { has_sib = true; break; }
            }
            if (has_sib || max_deg <= 2) continue; // skip sibling-leaf trees and paths
            vector<pair<int, int>> edges;
            for (int u = 0; u < n; ++u)
                for (int v : adj[u]) if (u < v) edges.push_back({u, v});
            sfnp.push_back({canonical_tree(adj), std::move(edges)});
        }
        sort(sfnp.begin(), sfnp.end(), [](const TreeItem &a, const TreeItem &b) {
            return a.canon < b.canon;
        });

        int N = (int)sfnp.size();
        grand_sfnp += N;
        vector<Witness> results(N);
        atomic<int> idx(0);
        atomic<int> classA(0), classB(0), r3_ok(0), r4_from_A(0), r4_from_B(0), fails(0);

        int h_orig = (n - 1) / 2;
        int n_red = n - 2;

        auto worker = [&](int tid) {
            while (true) {
                int i = idx.fetch_add(1);
                if (i >= N) break;
                RNG rng(77777ULL * (uint64_t)(n * 100000 + i + 1) + 98765ULL);
                const auto &item = sfnp[i];
                const auto &edges = item.edges;
                vector<vector<int>> adj(n);
                for (auto [u, v] : edges) { adj[u].push_back(v); adj[v].push_back(u); }
                vector<int> leaves;
                for (int v = 0; v < n; ++v) if (adj[v].size() == 1) leaves.push_back(v);

                auto make_sub = [&](int r1, int r2, vector<int> &mp) {
                    mp.assign(n, -1); int c = 0;
                    for (int v = 0; v < n; ++v) if (v != r1 && v != r2) mp[v] = c++;
                    vector<pair<int, int>> se;
                    for (auto [u, v] : edges) if (mp[u] != -1 && mp[v] != -1) se.push_back({mp[u], mp[v]});
                    return se;
                };

                vector<tuple<int, int, int>> deg3_sites;
                for (int v0 : leaves) {
                    int v1 = adj[v0][0];
                    if (adj[v1].size() == 2) {
                        int v2 = (adj[v1][0] == v0) ? adj[v1][1] : adj[v1][0];
                        if (adj[v2].size() >= 3) deg3_sites.push_back({v0, v1, v2});
                    }
                }

                Witness w;
                w.n = n;
                w.canon = item.canon;
                w.orig_edges = edges;
                w.struct_class = deg3_sites.empty() ? 'B' : 'A';
                if (w.struct_class == 'A') classA++; else classB++;

                bool found = false;
                if (!deg3_sites.empty()) {
                    // Escalating budgets for R3 priority
                    const pair<int, int> budgets[] = {{40, 5000}, {200, 10000}, {800, 15000}};
                    for (auto [restarts, steps] : budgets) {
                        for (auto [v0, v1, v2] : deg3_sites) {
                            vector<int> mp, lbls;
                            auto se = make_sub(v0, v1, mp);
                            if (find_seg_cond(n_red, se, 0, mp[v2], -1, 0, rng, restarts, steps, lbls)) {
                                w.move = "R3";
                                w.d1 = v0; w.d2 = v1;
                                w.red_labels = std::move(lbls);
                                found = true;
                                break;
                            }
                        }
                        if (found) break;
                    }
                    if (found) { r3_ok++; results[i] = std::move(w); continue; }
                }

                // Fallback R4 (target |f*(u) - f*(v)| = h_orig)
                const pair<int, int> budgets4[] = {{40, 5000}, {200, 10000}, {800, 15000}};
                for (auto [restarts, steps] : budgets4) {
                    for (size_t a = 0; a < leaves.size() && !found; ++a) {
                        for (size_t b = a + 1; b < leaves.size() && !found; ++b) {
                            int l1 = leaves[a], l2 = leaves[b];
                            int u = adj[l1][0], v = adj[l2][0];
                            if (u == v) continue;
                            vector<int> mp, lbls;
                            auto se = make_sub(l1, l2, mp);
                            if (find_seg_cond(n_red, se, 1, mp[u], mp[v], h_orig, rng, restarts, steps, lbls)) {
                                w.move = "R4";
                                w.d1 = l1; w.d2 = l2;
                                w.red_labels = std::move(lbls);
                                found = true;
                            }
                        }
                    }
                    if (found) break;
                }

                if (found) {
                    if (w.struct_class == 'A') r4_from_A++; else r4_from_B++;
                } else {
                    w.move = "FAIL";
                    w.d1 = -1; w.d2 = -1;
                    fails++;
                }
                results[i] = std::move(w);
            }
        };

        vector<thread> ths;
        int nthreads = max(1u, min(8u, thread::hardware_concurrency()));
        for (int t = 0; t < nthreads; ++t) ths.emplace_back(worker, t);
        for (auto &t : ths) t.join();

        for (const auto &w : results) {
            fout << w.n << " " << w.canon << " " << w.struct_class << " " << w.move
                 << " " << w.d1 << " " << w.d2 << " ";
            for (size_t k = 0; k < w.orig_edges.size(); ++k) {
                if (k) fout << ",";
                fout << w.orig_edges[k].first << "-" << w.orig_edges[k].second;
            }
            fout << " ";
            for (size_t k = 0; k < w.red_labels.size(); ++k) {
                if (k) fout << ",";
                fout << w.red_labels[k];
            }
            fout << "\n";
        }

        cout << "n=" << n
             << " | total=" << total_trees
             << " | sfnp=" << N
             << " | classA(has_R3_site)=" << classA
             << " | classB(no_R3_site)=" << classB
             << " | R3_ok=" << r3_ok
             << " | R4_from_A=" << r4_from_A
             << " | R4_from_B=" << r4_from_B
             << " | fails=" << fails << "\n" << flush;
    }

    auto dt_tot = chrono::duration<double>(chrono::steady_clock::now() - t0).count();
    cout << "ALL DONE in " << dt_tot << "s | grand_total_trees=" << grand_total_trees
         << " | grand_sfnp=" << grand_sfnp << "\n";
    return 0;
}
