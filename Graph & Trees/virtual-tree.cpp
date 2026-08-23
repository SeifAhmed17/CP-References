/*
 * VIRTUAL TREE — compress k marked nodes into an O(k) tree, per query
 * -------------------------------------------------------------------
 * Query gives k marked nodes (sum of k over all queries bounded): build the
 * tree containing ONLY the marked nodes plus their pairwise LCAs (<= 2k-1
 * nodes total), edges = compressed ancestor paths. Then run any O(size)
 * tree DP on it instead of touching the full tree per query.
 *
 * NEEDS from lca.cpp: lca(u, v), plus Euler times in[u]/out[u] set by its
 * dfs (timer: in[u] = t++ on entry, out[u] = t++ on exit).
 *
 * USAGE:
 *   init(n);                              // once
 *   int root = build(marked);             // per query; fills vadj
 *   ... dfs over vadj from root ...
 *   cleanup();                            // MUST: clears only touched nodes
 *   !! never memset/assign the whole vadj per query — that is O(n q).
 *
 * RECALL — why adjacent-pair LCAs suffice: sorted by in[], the LCA of any
 * two marked nodes equals the LCA of some ADJACENT pair in that order.
 * Construction is one stack sweep keeping the current root-to-node path;
 * edge weight (if needed) = depth[child] - depth[parent] (real path length).
 */
namespace VT
{
    vector<vector<int>> vadj;             // virtual adjacency, directed root -> child
    vector<int> used;

    void init(int n) { vadj.assign(n, {}); }

    bool isAnc(int a, int b) { return in[a] <= in[b] && out[b] <= out[a]; }   // O(1)

    int build(vector<int> nodes) {
        auto byTin = [](int a, int b) { return in[a] < in[b]; };
        sort(all(nodes), byTin);
        for (int i = sz(nodes) - 1; i > 0; i--)         // adjacent pairs cover ALL LCAs
            nodes.pb(lca(nodes[i-1], nodes[i]));
        sort(all(nodes), byTin);
        nodes.erase(unique(all(nodes)), nodes.end());   // first node = root (ancestor of all)

        vector<int> st = {nodes[0]};                    // stack = current root path
        for (int i = 1; i < sz(nodes); i++) {
            int u = nodes[i];
            while (!isAnc(st.back(), u)) {              // top is done: attach it & pop
                int v = st.back(); st.pop_back();
                vadj[st.back()].pb(v);
            }
            st.pb(u);
        }
        while (sz(st) > 1) { int v = st.back(); st.pop_back(); vadj[st.back()].pb(v); }

        used = nodes;
        return nodes[0];
    }

    void cleanup() { for (int u : used) vadj[u].clear(); }
}
