/*
 * VIRTUAL TREE — self-contained: Euler tour + binary-lifting LCA included
 * -----------------------------------------------------------------------
 * Query gives k "special" nodes: build the tree of ONLY those nodes plus the
 * LCAs of tin-consecutive pairs (size m <= 2k-1), edges weighted by the REAL
 * tree distance. Construction: O(k log k + k log n) per query.
 * Result uses COMPRESSED LOCAL IDs 0..m-1 -> per-query DP needs no N-sized
 * arrays and no cleanup at all.
 *
 * USAGE:
 *   VirtualTree T;  T.init(n);  T.addEdge(u, v)...;  T.build(root);   // once
 *   VTree vt = T.buildVirtual(special);                               // per query
 *   vt.nodes[u]  = original label of local u (sorted by tin; vt.root == 0)
 *   vt.adj[u]    = {local child, weight = distance in the REAL tree}
 *   vt.id(orig)  = local id of an original node (must be in the vtree)
 *   Mark specials:  for (int s : special) isSpec[vt.id(s)] = 1;
 *
 * RECALL — why it works:
 *   - LCA of ANY two specials = LCA of some tin-CONSECUTIVE pair -> closure
 *     needs only adjacent pairs, and its tin-smallest element is the root.
 *   - Stack sweep in tin order keeps the current root->node path; every
 *     ancestor of the incoming node is still on it, so "pop non-ancestors,
 *     attach to the top" finds the true virtual parent (attach-on-push).
 *   - Edge weight = depth[child] - depth[parent] (parent IS an ancestor).
 * Duplicate specials are deduped internally; k = 1 gives a single-node tree.
 * DFS is ITERATIVE -> no recursion depth limits. 1- or 0-indexed both fine.
 */
struct VTree {
    vector<int> nodes;                        // local id -> original node
    vector<vector<pair<int, long long>>> adj; // adj[local] = {local child, weight}
    int root = 0;                             // always 0 (smallest tin)
    vector<pair<int, int>> byOrig;            // (original, local), sorted

    int id(int orig) const {                  // original -> local, O(log m)
        return lower_bound(byOrig.begin(), byOrig.end(), make_pair(orig, -1))->second;
    }
};

struct VirtualTree {
    int n, LOG, timer;
    vector<vector<int>> adj, up;              // up[j][u] = 2^j-th ancestor
    vector<int> tin, tout, depth;

    void init(int n_) {
        n = n_;
        LOG = 1; while ((1 << LOG) < n) LOG++;               // 2^LOG >= n
        adj.assign(n + 1, {});
        up.assign(LOG + 1, vector<int>(n + 1, 0));
        tin.assign(n + 1, 0); tout.assign(n + 1, 0); depth.assign(n + 1, 0);
        timer = 0;
    }
    void addEdge(int u, int v) { adj[u].push_back(v); adj[v].push_back(u); }

    void build(int root = 1) {                // iterative Euler DFS, then lifting table
        vector<int> it(n + 1, 0), stk = {root};
        up[0][root] = root; depth[root] = 0; tin[root] = timer++;
        while (!stk.empty()) {
            int u = stk.back();
            if (it[u] == (int)adj[u].size()) { tout[u] = timer++; stk.pop_back(); continue; }
            int v = adj[u][it[u]++];
            if (v == up[0][u]) continue;      // don't walk back to the parent
            up[0][v] = u; depth[v] = depth[u] + 1; tin[v] = timer++;
            stk.push_back(v);
        }
        for (int j = 1; j <= LOG; j++)
            for (int u = 0; u <= n; u++) up[j][u] = up[j-1][up[j-1][u]];
    }

    bool isAncestor(int u, int v) {           // u ancestor of v (or equal), O(1)
        return tin[u] <= tin[v] && tout[v] <= tout[u];
    }
    int lca(int u, int v) {
        if (isAncestor(u, v)) return u;
        if (isAncestor(v, u)) return v;
        for (int j = LOG; j >= 0; j--)
            if (!isAncestor(up[j][u], v)) u = up[j][u];      // highest non-ancestor
        return up[0][u];
    }

    VTree buildVirtual(vector<int> special) {
        auto byTin = [&](int a, int b) { return tin[a] < tin[b]; };
        sort(special.begin(), special.end(), byTin);
        special.erase(unique(special.begin(), special.end()), special.end());
        vector<int> vs = special;             // closure: specials + adjacent-pair LCAs
        for (int i = 1; i < (int)special.size(); i++)
            vs.push_back(lca(special[i-1], special[i]));
        sort(vs.begin(), vs.end(), byTin);
        vs.erase(unique(vs.begin(), vs.end()), vs.end());

        int m = vs.size();
        VTree vt;
        vt.nodes = vs;
        vt.adj.assign(m, {});
        for (int i = 0; i < m; i++) vt.byOrig.push_back({vs[i], i});
        sort(vt.byOrig.begin(), vt.byOrig.end());

        vector<int> stk = {0};                // stack of LOCAL ids: current root path
        for (int i = 1; i < m; i++) {
            int u = vs[i];
            while (!isAncestor(vs[stk.back()], u)) stk.pop_back();
            int p = stk.back();               // deepest ancestor of u in the closure
            vt.adj[p].push_back({i, (long long)depth[u] - depth[vs[p]]});
            stk.push_back(i);
        }
        return vt;                            // vt.root == 0, no cleanup needed
    }
};

// DEMO / self-check (delete in contest). Tree: 1-2 1-3 2-4 2-5 3-6 3-7 4-8 4-9 5-10,
// special {8,9,10,7} -> vtree {1,2,4,8,9,10,7}, edges 1-2(1) 2-4(1) 4-8(1) 4-9(1) 2-10(2) 1-7(2).
/*
int main() {
    VirtualTree T; T.init(10);
    int E[][2] = {{1,2},{1,3},{2,4},{2,5},{3,6},{3,7},{4,8},{4,9},{5,10}};
    for (auto& e : E) T.addEdge(e[0], e[1]);
    T.build(1);
    VTree vt = T.buildVirtual({8, 9, 10, 7});
    assert((int)vt.nodes.size() == 7 && vt.nodes[vt.root] == 1);
    map<pair<int,int>, long long> got;                       // edges in ORIGINAL labels
    for (int u = 0; u < (int)vt.nodes.size(); u++)
        for (auto [v, w] : vt.adj[u]) got[{vt.nodes[u], vt.nodes[v]}] = w;
    map<pair<int,int>, long long> want =
        {{{1,2},1}, {{2,4},1}, {{4,8},1}, {{4,9},1}, {{2,10},2}, {{1,7},2}};
    assert(got == want);
    assert(vt.nodes[vt.id(10)] == 10 && vt.nodes[vt.id(1)] == 1);
    assert((int)T.buildVirtual({6}).nodes.size() == 1);      // k = 1 edge case
    cout << "VIRTUAL TREE DEMO OK\n";
}
*/
