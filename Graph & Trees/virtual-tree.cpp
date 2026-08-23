/*
 * VIRTUAL TREE — flat style: Euler tour + binary-lifting LCA included
 * -------------------------------------------------------------------
 * Query gives k "special" nodes: build the tree of ONLY those nodes plus the
 * LCAs of tin-consecutive pairs (size m <= 2k-1), edges weighted by the REAL
 * tree distance. Construction: O(k log k + k log n) per query.
 * Result uses COMPRESSED LOCAL IDs 0..m-1 -> per-query DP needs no N-sized
 * arrays and no cleanup at all. Needs base-template N and LOG (2^LOG >= N).
 *
 * USAGE:
 *   read edges into adj[]; build(root);            // once
 *   buildVirtual(special);                         // per query
 *   vnodes[u]  = original label of local u (sorted by tin; ROOT = local 0)
 *   vadj[u]    = {local child, weight = distance in the REAL tree}
 *   vid(orig)  = local id of an original node (must be in the vtree)
 *   Mark specials:  for (int s : special) isSpec[vid(s)] = 1;
 *   Multi-test: clear adj[1..n] and set timer = 0 (tin/tout are overwritten).
 *
 * RECALL — why it works:
 *   - LCA of ANY two specials = LCA of some tin-CONSECUTIVE pair -> closure
 *     needs only adjacent pairs, and its tin-smallest element is the root.
 *   - Stack sweep in tin order keeps the current root->node path; every
 *     ancestor of the incoming node is still on it, so "pop non-ancestors,
 *     attach to the top" finds the true virtual parent (attach-on-push).
 *   - Edge weight = dep[child] - dep[parent] (parent IS an ancestor).
 * Duplicate specials are deduped internally; k = 1 gives a single-node tree.
 * DFS is ITERATIVE -> no recursion depth limits. 1- or 0-indexed both fine.
 */
vector<int> adj[N];
int up[LOG][N], tin[N], tout[N], dep[N], timer_ = 0;

void build(int root) {                    // iterative Euler DFS, then lifting table
    vector<int> it(N, 0), stk = {root};
    up[0][root] = root; dep[root] = 0; tin[root] = timer_++;
    while (!stk.empty()) {
        int u = stk.back();
        if (it[u] == sz(adj[u])) { tout[u] = timer_++; stk.pop_back(); continue; }
        int v = adj[u][it[u]++];
        if (v == up[0][u]) continue;      // don't walk back to the parent
        up[0][v] = u; dep[v] = dep[u] + 1; tin[v] = timer_++;
        stk.pb(v);
    }
    for (int j = 1; j < LOG; j++)
        for (int u = 0; u < N; u++) up[j][u] = up[j-1][up[j-1][u]];
}

bool isAnc(int u, int v) {                // u ancestor of v (or equal), O(1)
    return tin[u] <= tin[v] && tout[v] <= tout[u];
}
int lca(int u, int v) {
    if (isAnc(u, v)) return u;
    if (isAnc(v, u)) return v;
    for (int j = LOG - 1; j >= 0; j--)
        if (!isAnc(up[j][u], v)) u = up[j][u];       // highest non-ancestor
    return up[0][u];
}

// ---- virtual tree of the last buildVirtual() call, in LOCAL ids 0..m-1 ----
vector<int> vnodes;                       // local id -> original node; root = local 0
vector<vector<pair<int,ll>>> vadj;        // vadj[local] = {local child, weight}

int vid(int orig) {                       // original -> local (vnodes is tin-sorted)
    return lower_bound(all(vnodes), orig, [](int a, int b){ return tin[a] < tin[b]; }) - vnodes.begin();
}

void buildVirtual(vector<int> special) {
    auto byTin = [](int a, int b) { return tin[a] < tin[b]; };
    sort(all(special), byTin);
    special.erase(unique(all(special)), special.end());
    vector<int> vs = special;             // closure: specials + adjacent-pair LCAs
    for (int i = 1; i < sz(special); i++) vs.pb(lca(special[i-1], special[i]));
    sort(all(vs), byTin);
    vs.erase(unique(all(vs)), vs.end());

    int m = sz(vs);
    vnodes = vs;
    vadj.assign(m, {});
    vector<int> stk = {0};                // stack of LOCAL ids: current root path
    for (int i = 1; i < m; i++) {
        int u = vs[i];
        while (!isAnc(vs[stk.back()], u)) stk.pop_back();
        int p = stk.back();               // deepest ancestor of u in the closure
        vadj[p].pb({i, (ll)dep[u] - dep[vs[p]]});
        stk.pb(i);
    }
}

// DEMO / self-check (delete in contest). Tree: 1-2 1-3 2-4 2-5 3-6 3-7 4-8 4-9 5-10,
// special {8,9,10,7} -> vtree {1,2,4,8,9,10,7}, edges 1-2(1) 2-4(1) 4-8(1) 4-9(1) 2-10(2) 1-7(2).
/*
int main() {
    int E[][2] = {{1,2},{1,3},{2,4},{2,5},{3,6},{3,7},{4,8},{4,9},{5,10}};
    for (auto& e : E) adj[e[0]].pb(e[1]), adj[e[1]].pb(e[0]);
    build(1);
    buildVirtual({8, 9, 10, 7});
    assert(sz(vnodes) == 7 && vnodes[0] == 1);
    map<pair<int,int>, ll> got, want = {{{1,2},1},{{2,4},1},{{4,8},1},{{4,9},1},{{2,10},2},{{1,7},2}};
    for (int u = 0; u < sz(vnodes); u++)
        for (auto [v, w] : vadj[u]) got[{vnodes[u], vnodes[v]}] = w;
    assert(got == want);
    assert(vnodes[vid(10)] == 10 && vnodes[vid(1)] == 1);
    buildVirtual({6});
    assert(sz(vnodes) == 1 && vnodes[0] == 6);       // k = 1 edge case
    cout << "VIRTUAL TREE DEMO OK\n";
}
*/
