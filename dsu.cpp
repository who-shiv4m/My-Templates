/*
 * ============================================================
 *  DSU (Disjoint Set Union) Add-on for the CP Template   — SHIV4M AN4ND
 * ============================================================
 *  WHAT IT IS
 *    Keeps track of groups (sets) of elements. It can:
 *      - merge two groups                      unite(a, b)
 *      - check if two elements are together    same(a, b)
 *    Both are almost O(1) (technically O(α(n)), which is at most 4 in practice).
 *
 *    Real-life picture: people joining friend circles. "Are Amit and Riya
 *    in the same circle?" -> same(amit, riya).
 *
 *    Used for: connected components, cycle detection in undirected graphs,
 *    Kruskal's MST, and "merge these groups" problems.
 *
 *  WHERE TO PUT IT
 *    Copy-paste this whole block into template.cpp, right AFTER:
 *        const ll maxN = 1e6 + 5;
 *    It only needs ll, vl and rep from the main template.
 *
 * ------------------------------------------------------------
 *  1) DSU    (path compression + union by size)
 * ------------------------------------------------------------
 *    DSU d(n);              // Elements 0 .. n-1, each in its own group
 *    d.unite(a, b);         // Merge the groups of a and b. Returns false if already together
 *    d.same(a, b);          // true if a and b are in the same group
 *    d.find(a);             // "Leader" (representative) of a's group
 *    d.size(a);             // Number of elements in a's group
 *    d.components;          // Current number of groups
 *    d.groups();            // List of all groups, e.g. {{0, 2}, {1}, {3, 4}}
 *
 *    Cycle check (undirected): when adding edge (u, v),
 *        if (!d.unite(u, v)) -> u and v were already connected, so this edge makes a cycle
 *
 * ------------------------------------------------------------
 *  2) RollbackDSU    (can UNDO unions)
 * ------------------------------------------------------------
 *    For offline problems where you add edges, answer, then remove the
 *    most recent edges again (divide & conquer, DFS over a query tree, ...).
 *    find() is O(log n) here, because path compression would make undo impossible.
 *
 *    RollbackDSU r(n);
 *    ll snap = r.snapshot();   // Remember the current state
 *    r.unite(a, b); ...
 *    r.rollback(snap);         // Undo everything since the snapshot
 * ============================================================
 */

/**************************** DSU ******************************/
struct DSU
{
    vl parent, sz;
    ll components;

    DSU(ll n) : parent(n), sz(n, 1), components(n)
    {
        rep(i, 0, n) parent[i] = i;   // Everyone starts as their own leader
    }

    // Leader of x's group. Path compression: every node on the way points straight to the leader
    ll find(ll x)
    {
        while (parent[x] != x)
        {
            parent[x] = parent[parent[x]];   // Skip one level (path halving)
            x = parent[x];
        }
        return x;
    }

    bool unite(ll a, ll b)
    {
        a = find(a), b = find(b);
        if (a == b) return false;
        if (sz[a] < sz[b]) swap(a, b);   // Union by size: attach the smaller group under the bigger one
        parent[b] = a;
        sz[a] += sz[b];
        components--;
        return true;
    }

    bool same(ll a, ll b) { return find(a) == find(b); }
    ll size(ll x) { return sz[find(x)]; }

    vector<vl> groups()
    {
        ll n = parent.size();
        vector<vl> byLeader(n), res;
        rep(i, 0, n) byLeader[find(i)].push_back(i);
        for (auto &g : byLeader) if (!g.empty()) res.push_back(g);
        return res;
    }
};

/**************************** ROLLBACK DSU ******************************/
struct RollbackDSU
{
    vl parent, sz;
    ll components;
    vector<pl> history;   // {child that was attached, its new parent} for every successful unite

    RollbackDSU(ll n) : parent(n), sz(n, 1), components(n)
    {
        rep(i, 0, n) parent[i] = i;
    }

    ll find(ll x) { while (parent[x] != x) x = parent[x]; return x; }   // No compression

    bool unite(ll a, ll b)
    {
        a = find(a), b = find(b);
        if (a == b) return false;
        if (sz[a] < sz[b]) swap(a, b);
        parent[b] = a;
        sz[a] += sz[b];
        components--;
        history.push_back({b, a});
        return true;
    }

    bool same(ll a, ll b) { return find(a) == find(b); }
    ll size(ll x) { return sz[find(x)]; }

    ll snapshot() { return history.size(); }

    void rollback(ll snap)
    {
        while ((ll)history.size() > snap)
        {
            auto [child, par] = history.back();
            history.pop_back();
            parent[child] = child;
            sz[par] -= sz[child];
            components++;
        }
    }
};
