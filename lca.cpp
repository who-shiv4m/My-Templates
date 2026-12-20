/*
 * ============================================================
 *  LCA (Binary Lifting) Add-on for the CP Template   — SHIV4M AN4ND
 * ============================================================
 *  WHAT IT IS
 *    For a tree, answers in O(log n):
 *      - lca(u, v)          lowest common ancestor: the deepest node that is
 *                           an ancestor of BOTH u and v
 *      - kthAncestor(v, k)  go k steps up from v
 *      - dist(u, v)         number of edges on the path u -> v
 *      - pathMax(u, v)      biggest edge weight on the path u -> v
 *
 *    Real-life picture: a family tree. lca(you, cousin) = your shared
 *    grandparent; dist(you, cousin) = 4 (you -> parent -> grandparent -> aunt -> cousin).
 *
 *  WHERE TO PUT IT
 *    Copy-paste this whole block into template.cpp, right AFTER:
 *        const ll maxN = 1e6 + 5;
 *    It only needs ll, vl, pl, vpl and rep from the main template.
 *    Nodes are 0-indexed. If the input is 1-indexed, do u--, v-- when reading.
 *
 *  HOW TO USE IT
 *    Unweighted tree:                     Weighted tree:
 *      vector<vl> adj(n);                   vector<vpl> adj(n);   // {neighbour, weight}
 *      ... read n-1 edges ...               ... read n-1 edges ...
 *      LCA t(adj, 0);  // root = 0          LCA t(adj, 0);
 *
 *    t.lca(u, v)            -> lowest common ancestor
 *    t.kthAncestor(v, k)    -> k-th ancestor of v (k = 1 is the parent), -1 if it doesn't exist
 *    t.dist(u, v)           -> number of edges between u and v
 *    t.distW(u, v)          -> sum of edge weights between u and v   (weighted tree)
 *    t.pathMax(u, v)        -> max edge weight on the path           (weighted tree)
 *    t.pathMin(u, v)        -> min edge weight on the path           (weighted tree)
 *    t.kthOnPath(u, v, k)   -> k-th node on the path u -> v (k = 0 is u), -1 if too far
 *    t.isAncestor(u, v)     -> true if u is an ancestor of v (a node counts as its own ancestor)
 *    t.depth[v], t.parent(v)
 *
 *  HOW IT WORKS (short version)
 *    up[j][v] = the node 2^j steps above v. Any jump of k steps is a sum of
 *    powers of two (13 = 8 + 4 + 1), so it takes at most log n jumps.
 *    For lca: first lift the deeper node to the same depth, then lift BOTH
 *    as high as possible while they are still different. Their parent is the answer.
 *
 *    Builds with BFS (not recursion), so a tree that is a long line of 10^6 nodes is fine.
 *    Only nodes connected to the root are handled (so it must be a tree, not a forest).
 * ============================================================
 */

/**************************** LCA ******************************/
struct LCA
{
    ll n, LOG;
    vl depth;        // depth[v] = edges from the root to v
    vl wdepth;       // wdepth[v] = sum of weights from the root to v
    vector<vl> up;   // up[j][v] = 2^j-th ancestor of v (root's ancestor is the root itself)
    vector<vl> mx;   // mx[j][v] = max edge weight on those 2^j edges going up from v
    vector<vl> mn;   // mn[j][v] = min edge weight on those 2^j edges going up from v

    LCA(const vector<vl> &adj, ll root = 0) : LCA(toWeighted(adj), root) {}

    LCA(const vector<vpl> &adj, ll root = 0) : n(adj.size())
    {
        LOG = 1;
        while ((1LL << LOG) < n) LOG++;
        depth.assign(n, -1);
        wdepth.assign(n, 0);
        up.assign(LOG + 1, vl(n, root));
        mx.assign(LOG + 1, vl(n, LLONG_MIN));
        mn.assign(LOG + 1, vl(n, LLONG_MAX));

        // BFS from the root to find each node's parent, depth and parent-edge weight
        queue<ll> q;
        q.push(root);
        depth[root] = 0;
        while (!q.empty())
        {
            ll u = q.front(); q.pop();
            for (auto [v, w] : adj[u])
            {
                if (depth[v] != -1) continue;
                depth[v] = depth[u] + 1;
                wdepth[v] = wdepth[u] + w;
                up[0][v] = u;
                mx[0][v] = mn[0][v] = w;
                q.push(v);
            }
        }

        // 2^j steps = 2^(j-1) steps, then 2^(j-1) more
        rep(j, 1, LOG + 1) rep(v, 0, n)
        {
            ll mid = up[j - 1][v];
            up[j][v] = up[j - 1][mid];
            mx[j][v] = max(mx[j - 1][v], mx[j - 1][mid]);
            mn[j][v] = min(mn[j - 1][v], mn[j - 1][mid]);
        }
    }

    static vector<vpl> toWeighted(const vector<vl> &adj)
    {
        vector<vpl> res(adj.size());
        rep(u, 0, (ll)adj.size()) for (ll v : adj[u]) res[u].push_back({v, 1});
        return res;
    }

    ll parent(ll v) { return depth[v] == 0 ? -1 : up[0][v]; }

    ll kthAncestor(ll v, ll k)
    {
        if (k < 0 || k > depth[v]) return -1;
        rep(j, 0, LOG + 1) if (k >> j & 1) v = up[j][v];
        return v;
    }

    ll lca(ll u, ll v)
    {
        if (depth[u] < depth[v]) swap(u, v);
        u = kthAncestor(u, depth[u] - depth[v]);   // Same depth now
        if (u == v) return u;
        for (ll j = LOG; j >= 0; j--)
        {
            if (up[j][u] != up[j][v]) { u = up[j][u]; v = up[j][v]; }   // Jump only while still different
        }
        return up[0][u];
    }

    ll dist(ll u, ll v) { return depth[u] + depth[v] - 2 * depth[lca(u, v)]; }
    ll distW(ll u, ll v) { return wdepth[u] + wdepth[v] - 2 * wdepth[lca(u, v)]; }
    bool isAncestor(ll u, ll v) { return depth[u] <= depth[v] && kthAncestor(v, depth[v] - depth[u]) == u; }

    // k-th node on the path u -> v (k = 0 gives u, k = dist gives v)
    ll kthOnPath(ll u, ll v, ll k)
    {
        ll a = lca(u, v), du = depth[u] - depth[a], dv = depth[v] - depth[a];
        if (k < 0 || k > du + dv) return -1;
        if (k <= du) return kthAncestor(u, k);
        return kthAncestor(v, du + dv - k);
    }

    // Max / min edge weight on the path u -> v.  (LLONG_MIN / LLONG_MAX if u == v: no edges)
    ll pathMax(ll u, ll v) { return pathAgg(u, v, true); }
    ll pathMin(ll u, ll v) { return pathAgg(u, v, false); }

    // Same idea as lca(), but also track the max / min of every jump
    ll pathAgg(ll u, ll v, bool isMax)
    {
        ll res = isMax ? LLONG_MIN : LLONG_MAX;
        auto take = [&](ll j, ll x) { res = isMax ? max(res, mx[j][x]) : min(res, mn[j][x]); };
        if (depth[u] < depth[v]) swap(u, v);
        ll diff = depth[u] - depth[v];
        rep(j, 0, LOG + 1) if (diff >> j & 1) { take(j, u); u = up[j][u]; }
        if (u == v) return res;
        for (ll j = LOG; j >= 0; j--)
        {
            if (up[j][u] != up[j][v]) { take(j, u); take(j, v); u = up[j][u]; v = up[j][v]; }
        }
        take(0, u); take(0, v);
        return res;
    }
};
