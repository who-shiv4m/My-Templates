/*
 * ============================================================
 *  Graph Basics Add-on for the CP Template   — SHIV4M AN4ND
 *  (BFS, DFS, Dijkstra, 0-1 BFS, topological sort, grid BFS)
 * ============================================================
 *  WHERE TO PUT IT
 *    Copy-paste this whole block into template.cpp, right AFTER:
 *        const ll maxN = 1e6 + 5;
 *    It only needs ll, vl, pl, rep from the main template.
 *    All nodes are 0-indexed. If the input is 1-indexed, do u--, v-- when reading.
 *
 *  READING A GRAPH
 *    Unweighted:                           Weighted:
 *      vector<vl> adj(n);                    vector<vpl> adj(n);    // {neighbour, weight}
 *      rep(i, 0, m) {                        rep(i, 0, m) {
 *          ll u, v; cin >> u >> v;               ll u, v, w; cin >> u >> v >> w;
 *          u--, v--;                             u--, v--;
 *          adj[u].pb(v);                         adj[u].pb({v, w});
 *          adj[v].pb(u);  // skip if directed    adj[v].pb({u, w}); // skip if directed
 *      }                                     }
 *
 * ------------------------------------------------------------
 *  FUNCTIONS
 * ------------------------------------------------------------
 *    bfs(adj, src)              -> dist[v] = fewest edges from src to v (-1 if unreachable). O(n + m)
 *    multiBfs(adj, sources)     -> same, from the NEAREST of several sources
 *    components(adj)            -> comp[v] = component id of v (0, 1, 2, ...). Uses DFS
 *    dijkstra(adj, src, par)    -> shortest distances with weights >= 0 (INF if unreachable). O(m log n)
 *    getPath(par, target)       -> path src -> ... -> target, using the par from dijkstra / bfsPath
 *    zeroOneBfs(adj, src)       -> shortest distances when every weight is 0 or 1. O(n + m)
 *    topoSort(adj)              -> topological order of a DIRECTED graph; EMPTY if it has a cycle
 *    gridBfs(grid, sources)     -> BFS on a grid of chars; '#' is a wall
 *
 *  WHICH ONE DO I USE?
 *    All edges cost the same (or no weights) -> bfs
 *    Weights are only 0 and 1                -> zeroOneBfs   (faster than Dijkstra)
 *    Weights are any non-negative numbers    -> dijkstra
 *    "Do A before B" / dependency order      -> topoSort
 *    "Nearest X from every cell"             -> multiBfs / gridBfs with many sources
 * ============================================================
 */

/**************************** GRAPH BASICS ******************************/
const ll INF = LLONG_MAX / 4;   // "Unreachable". Divided by 4 so INF + INF can't overflow

// 4 directions: up, right, down, left. For 8 directions, add the 4 diagonals
const ll dx[4] = {-1, 0, 1, 0};
const ll dy[4] = {0, 1, 0, -1};
// const ll dx[8] = {-1, -1, -1, 0, 0, 1, 1, 1};
// const ll dy[8] = {-1, 0, 1, -1, 1, -1, 0, 1};

/*--------------- BFS (unweighted shortest path) ---------------*/
// Visits nodes level by level: first all at distance 1, then 2, ...
// so the first time we reach a node is with the fewest edges.
vl multiBfs(const vector<vl> &adj, const vl &sources)
{
    vl dist(adj.size(), -1);
    queue<ll> q;
    for (ll src : sources) if (dist[src] == -1) { dist[src] = 0; q.push(src); }
    while (!q.empty())
    {
        ll u = q.front(); q.pop();
        for (ll v : adj[u])
        {
            if (dist[v] != -1) continue;   // Already visited
            dist[v] = dist[u] + 1;
            q.push(v);
        }
    }
    return dist;
}

vl bfs(const vector<vl> &adj, ll src) { return multiBfs(adj, {src}); }

/*--------------- DFS / connected components ---------------*/
// Iterative DFS (an explicit stack), so deep graphs (n = 10^6 in a line) don't crash
// with a stack overflow the way recursion can.
vl components(const vector<vl> &adj)
{
    ll n = adj.size(), id = 0;
    vl comp(n, -1);
    rep(start, 0, n)
    {
        if (comp[start] != -1) continue;
        stack<ll> st;
        st.push(start);
        comp[start] = id;
        while (!st.empty())
        {
            ll u = st.top(); st.pop();
            for (ll v : adj[u]) if (comp[v] == -1) { comp[v] = id; st.push(v); }
        }
        id++;
    }
    return comp;   // Number of components = *max_element(all(comp)) + 1
}

/*--------------- Dijkstra (weights >= 0) ---------------*/
// Always expand the closest unfinished node next (min-heap).
// par[v] = previous node on the shortest path (for getPath). Pass a vl to fill it.
vl dijkstra(const vector<vpl> &adj, ll src, vl &par)
{
    ll n = adj.size();
    vl dist(n, INF);
    par.assign(n, -1);
    priority_queue<pl, vpl, greater<pl>> pq;   // {distance, node}, smallest distance on top
    dist[src] = 0;
    pq.push({0, src});
    while (!pq.empty())
    {
        auto [d, u] = pq.top(); pq.pop();
        if (d != dist[u]) continue;   // Old entry: we already found a shorter way to u
        for (auto [v, w] : adj[u])
        {
            if (dist[u] + w < dist[v])
            {
                dist[v] = dist[u] + w;
                par[v] = u;
                pq.push({dist[v], v});
            }
        }
    }
    return dist;
}

vl dijkstra(const vector<vpl> &adj, ll src) { vl par; return dijkstra(adj, src, par); }

// Rebuild the path to `target` using par. Empty if target is unreachable
// (check dist[target] != INF first; for the source itself it returns {src})
vl getPath(const vl &par, ll target)
{
    vl path;
    for (ll v = target; v != -1; v = par[v]) path.push_back(v);
    reverse(path.begin(), path.end());
    return path;
}

/*--------------- 0-1 BFS (weights 0 or 1) ---------------*/
// A deque instead of a heap: weight-0 edges go to the FRONT, weight-1 edges to the BACK
vl zeroOneBfs(const vector<vpl> &adj, ll src)
{
    vl dist(adj.size(), INF);
    deque<ll> dq;
    dist[src] = 0;
    dq.push_back(src);
    while (!dq.empty())
    {
        ll u = dq.front(); dq.pop_front();
        for (auto [v, w] : adj[u])
        {
            if (dist[u] + w < dist[v])
            {
                dist[v] = dist[u] + w;
                if (w == 0) dq.push_front(v);
                else dq.push_back(v);
            }
        }
    }
    return dist;
}

/*--------------- Topological sort (Kahn's algorithm) ---------------*/
// For a DIRECTED graph: an order where every edge u -> v has u before v.
// Repeatedly take a node with no remaining incoming edges.
// If some nodes are never taken, they sit on a cycle, so we return {}.
vl topoSort(const vector<vl> &adj)
{
    ll n = adj.size();
    vl indeg(n, 0), order;
    rep(u, 0, n) for (ll v : adj[u]) indeg[v]++;
    queue<ll> q;   // Use priority_queue<ll, vl, greater<ll>> for the lexicographically smallest order
    rep(u, 0, n) if (indeg[u] == 0) q.push(u);
    while (!q.empty())
    {
        ll u = q.front(); q.pop();
        order.push_back(u);
        for (ll v : adj[u]) if (--indeg[v] == 0) q.push(v);
    }
    if ((ll)order.size() != n) return {};   // Cycle found
    return order;
}

bool hasCycleDirected(const vector<vl> &adj) { return !adj.empty() && topoSort(adj).empty(); }

/*--------------- Grid BFS ---------------*/
// grid[i][j] is a char; cells equal to `wall` can't be entered.
// sources = list of starting cells {row, col}. Returns dist[i][j] (-1 if unreachable).
vector<vl> gridBfs(const vector<string> &grid, const vpl &sources, char wall = '#')
{
    ll rows = grid.size(), cols = grid[0].size();
    vector<vl> dist(rows, vl(cols, -1));
    queue<pl> q;
    for (auto [r, c] : sources) if (dist[r][c] == -1) { dist[r][c] = 0; q.push({r, c}); }
    while (!q.empty())
    {
        auto [r, c] = q.front(); q.pop();
        rep(d, 0, 4)
        {
            ll nr = r + dx[d], nc = c + dy[d];
            if (nr < 0 || nr >= rows || nc < 0 || nc >= cols) continue;   // Outside the grid
            if (grid[nr][nc] == wall || dist[nr][nc] != -1) continue;     // Wall or already visited
            dist[nr][nc] = dist[r][c] + 1;
            q.push({nr, nc});
        }
    }
    return dist;
}

/*
 * EXAMPLES (put inside letsGo):
 *
 *   // Shortest path 1 -> n with weights, and print the path
 *   ll n, m; cin >> n >> m;
 *   vector<vpl> adj(n);
 *   rep(i, 0, m) { ll u, v, w; cin >> u >> v >> w; u--, v--; adj[u].pb({v, w}); adj[v].pb({u, w}); }
 *   vl par;
 *   vl dist = dijkstra(adj, 0, par);
 *   if (dist[n - 1] == INF) out(-1);
 *   else { for (ll v : getPath(par, n - 1)) cout << v + 1 << " "; cout << nl; }
 *
 *   // Grid: distance from 'S' to every cell
 *   ll r, c; cin >> r >> c;
 *   vector<string> g(r); cin >> g;
 *   vpl src;
 *   rep(i, 0, r) rep(j, 0, c) if (g[i][j] == 'S') src.pb({i, j});
 *   auto d = gridBfs(g, src);
 */
