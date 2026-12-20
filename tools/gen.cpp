/*
 * ============================================================
 *  Random Test Generator
 * ============================================================
 *  WHAT IT IS
 *    A separate program (NOT pasted into the template) that prints a random
 *    test case. The stress script runs it with a different seed each time:
 *        ./gen 1     ./gen 2     ./gen 3   ...
 *    The same seed always gives the same test, so a failing test can be reproduced.
 *
 *  HOW TO USE IT
 *    1. Edit main() at the bottom to print input in YOUR problem's format.
 *    2. Keep the numbers SMALL (n around 1 to 10). When your code fails, a
 *       tiny input is much easier to debug by hand.
 *    3. Run it through stress.sh / stress.bat (see the README).
 *
 *  HELPERS
 *    rnd(l, r)                    -> random integer in [l, r]
 *    randArray(n, l, r)           -> n random integers in [l, r]
 *    randPerm(n)                  -> random permutation of 1..n
 *    randString(n, "abc")         -> random string using only those characters
 *    randTree(n)                  -> n-1 edges of a random tree (1-indexed)
 *    randGraph(n, m)              -> m edges, no self-loops, no duplicate edges (1-indexed)
 *    randConnectedGraph(n, m)     -> same, but guaranteed connected (needs m >= n-1)
 *    print(v)                     -> prints a vector on one line
 *    printEdges(e) / printEdges(e, l, r) -> prints edges, optionally with random weights in [l, r]
 * ============================================================
 */
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using pl = pair<ll, ll>;

mt19937_64 rng;

ll rnd(ll l, ll r) { return uniform_int_distribution<ll>(l, r)(rng); }

vector<ll> randArray(ll n, ll l, ll r)
{
    vector<ll> a(n);
    for (auto &x : a) x = rnd(l, r);
    return a;
}

vector<ll> randPerm(ll n)
{
    vector<ll> p(n);
    iota(p.begin(), p.end(), 1);
    shuffle(p.begin(), p.end(), rng);
    return p;
}

string randString(ll n, const string &chars = "abcdefghijklmnopqrstuvwxyz")
{
    string res(n, ' ');
    for (auto &c : res) c = chars[rnd(0, chars.size() - 1)];
    return res;
}

// Random tree: node i attaches to a random earlier node, then labels are shuffled
vector<pl> randTree(ll n)
{
    vector<ll> label = randPerm(n);
    vector<pl> edges;
    for (ll i = 1; i < n; i++) edges.push_back({label[rnd(0, i - 1)], label[i]});
    shuffle(edges.begin(), edges.end(), rng);
    return edges;
}

// Random simple graph (no self-loops, no repeated edges). m is capped at n*(n-1)/2
vector<pl> randGraph(ll n, ll m, vector<pl> start = {})
{
    m = min(m, n * (n - 1) / 2);
    set<pl> used;
    for (auto [u, v] : start) used.insert({min(u, v), max(u, v)});
    while ((ll)used.size() < m)
    {
        ll u = rnd(1, n), v = rnd(1, n);
        if (u == v) continue;
        used.insert({min(u, v), max(u, v)});
    }
    vector<pl> edges;
    for (auto [u, v] : used)
    {
        if (rnd(0, 1)) swap(u, v);
        edges.push_back({u, v});
    }
    shuffle(edges.begin(), edges.end(), rng);
    return edges;
}

// Connected: start from a random tree, then add random extra edges
vector<pl> randConnectedGraph(ll n, ll m) { return randGraph(n, max(m, n - 1), randTree(n)); }

template <typename T>
void print(const vector<T> &v)
{
    for (size_t i = 0; i < v.size(); i++) cout << v[i] << " \n"[i + 1 == v.size()];
    if (v.empty()) cout << '\n';
}

void printEdges(const vector<pl> &e) { for (auto [u, v] : e) cout << u << " " << v << '\n'; }
void printEdges(const vector<pl> &e, ll l, ll r) { for (auto [u, v] : e) cout << u << " " << v << " " << rnd(l, r) << '\n'; }

int main(int argc, char *argv[])
{
    rng.seed(argc > 1 ? atoll(argv[1]) : 0);   // Seed from the command line

    /*********** EDIT BELOW: print ONE test in your problem's input format ***********/

    cout << 1 << '\n';   // Number of test cases (the template reads tc first)

    ll n = rnd(1, 8);
    cout << n << '\n';
    print(randArray(n, 1, 10));

    // Other examples:
    //   cout << randString(rnd(1, 10), "ab") << '\n';
    //   ll n = rnd(2, 8); cout << n << '\n'; printEdges(randTree(n));
    //   ll n = rnd(2, 6), m = rnd(n - 1, n * (n - 1) / 2);
    //   cout << n << " " << m << '\n'; printEdges(randConnectedGraph(n, m), 1, 10);

    return 0;
}
