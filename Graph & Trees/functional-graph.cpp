/*
 * FUNCTIONAL GRAPH (every node has exactly ONE out-edge: u -> par[u])
 * -------------------------------------------------------------------
 * Shape: each component = ONE cycle + trees (tails) hanging into it ("rho" shape).
 * Permutation = special case: only cycles, no tails.
 *
 * WHAT EACH ARRAY MEANS (0-indexed):
 *   len[u]   = # distinct nodes visited from u (u included). On a cycle = cycle length.
 *   entry[u] = first cycle node reached from u (itself if u is on a cycle).
 *   depth[u] = steps from u to entry[u] (0 on a cycle). Also = len[u] - len[entry[u]].
 *   cyc[u]   = cycle id, ONLY for cycle nodes (-1 on tails)  -> use cyc[entry[u]].
 *   pos[u]   = index on its cycle in arrow order, ONLY cycle nodes -> use pos[entry[u]].
 *   cn[c]    = nodes of cycle c in arrow order (cn[c][pos[x]] == x).
 *   L        = length of u's cycle = len[entry[u]]   (no array needed).
 *   One step on a cycle = pos + 1 (mod L);  cycle distance a -> b = (pos[b] - pos[a] + L) % L.
 *
 * SETUP:  n = ..., par.assign(n, 0); read par (0-indexed); build();
 *
 * RECALL — how build works (3-state walk: 0 new, 1 on current path, 2 done):
 *   Walk from s pushing nodes on `path` until hitting a visited node u.
 *   vis[u] == 1 -> u is on THIS path -> path[u..end] is a NEW cycle: fill len/entry/pos/cyc.
 *   vis[u] == 2 -> u was finished by an older walk -> no new cycle, whole path is tail.
 *   Fill the tail BACKWARDS (len/depth = par's + 1, entry = entry[par]) — par[x] is later in path.
 *   Every node enters a path once -> O(n). Lifting table O(n log n).
 *
 * QUERIES:
 *   kth(u, k)  : node after k steps, k up to 1e18. O(1) once on the cycle, else lifting.
 *                LOG only covers tails (k < depth <= n), so no LOG = 60 needed.
 *   dist(u, v) : min steps u -> v, -1 if never. (CSES Planets Queries II)
 *   key(u)     : u, v moving together end on the SAME node forever
 *                <=> cyc[entry[u]] == cyc[entry[v]] && key(u) == key(v).
 *
 * CLASSIC USES:
 *   len               : # distinct nodes from u (CSES Planets Cycles); # reachable pairs = sum len (ABC357 E)
 *   entry             : first repeated node from u (CF 1020B Badge)
 *   cn / cyc          : per-cycle aggregate, e.g. min cost per cycle (CF 1027D Mouse Hunt, ABC256 E)
 *   kth               : k-th successor, huge k (ABC167 D Teleporter, CSES Planets Queries I)
 *   key               : collisions of walkers moving together (CF 1335F Robots on a Grid)
 *   permutation       : p^k(u) = kth(u, k); min swaps to sort = n - sz(cn);
 *                       order of p = lcm of cycle lengths (CF 612E, CF 1867D)
 *   Spot it: "x -> a[x]", "each one points to one", teleporters, permutation, "repeat 1e18 times".
 *
 * Stress-tested vs brute force: len, entry, depth, L, kth (k up to 1e18), dist, key.
 */
int n, LOG;
vector<int> par, len, entry, depth, pos, cyc;
vector<vector<int>> anc, cn;

void build() {
    vector<int> vis(n);
    len.assign(n, 0), entry.assign(n, 0), depth.assign(n, 0);
    pos.assign(n, -1), cyc.assign(n, -1), cn.clear();

    for (int s = 0; s < n; s++) if (!vis[s]) {
        vector<int> path;
        int u = s;
        while (!vis[u]) vis[u] = 1, path.pb(u), u = par[u];
        int i = sz(path);
        if (vis[u] == 1) {                                   // closed a NEW cycle
            int st = find(all(path), u) - path.begin();
            cn.pb({});
            for (int j = st; j < sz(path); j++) {
                int x = path[j];
                len[x] = sz(path) - st, entry[x] = x, pos[x] = j - st, cyc[x] = sz(cn) - 1;
                cn.back().pb(x);
            }
            i = st;
        }
        while (i--) {                                        // tail, backwards
            int x = path[i];
            len[x] = len[par[x]] + 1, entry[x] = entry[par[x]], depth[x] = depth[par[x]] + 1;
        }
        for (int x : path) vis[x] = 2;
    }

    LOG = __lg(n) + 2;                                       // 2^LOG > n
    anc.assign(LOG, par);
    for (int k = 1; k < LOG; k++) for (int v = 0; v < n; v++) anc[k][v] = anc[k-1][anc[k-1][v]];
}

// node after k steps from u (k up to 1e18)
int kth(int u, ll k) {
    int e = entry[u], L = len[e], d = depth[u];
    if (k >= d) return cn[cyc[e]][(pos[e] + (k - d)) % L];   // already on the cycle
    for (int i = 0; i < LOG; i++) if (k >> i & 1) u = anc[i][u];
    return u;
}

// min steps u -> v, -1 if v is never reached
int dist(int u, int v) {
    int e = entry[u], L = len[e];
    if (len[u] >= len[v] && kth(u, len[u] - len[v]) == v) return len[u] - len[v];     // v ahead of u
    if (entry[v] == v && cyc[v] == cyc[e]) return depth[u] + (pos[v] - pos[e] + L) % L;  // v on u's cycle
    return -1;
}

// u, v moving together end on the SAME node forever <=> same cyc[entry] AND same key
int key(int u) { int e = entry[u], L = len[e]; return ((pos[e] - depth[u]) % L + L) % L; }
