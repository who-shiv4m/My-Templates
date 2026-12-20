/*
 * ============================================================
 *  Sparse Table Add-on for the CP Template
 * ============================================================
 *  WHAT IT IS
 *    For an array that NEVER CHANGES, answers range min / max / gcd / and / or
 *    in O(1) per query, after O(n log n) preprocessing.
 *    It's faster than a segment tree for these, but it can't handle updates.
 *
 *    Real-life picture: a fixed list of daily temperatures. "Coldest day
 *    between day 10 and day 200?" is answered instantly, as often as you like.
 *
 *  WHERE TO PUT IT
 *    Copy-paste this whole block into template.cpp, right AFTER:
 *        const ll maxN = 1e6 + 5;
 *    It only needs ll, vl and rep from the main template.
 *
 *  HOW TO USE IT   (0-indexed, both ends included)
 *    SparseTable<MinOp> mn(a);      mn.query(l, r)   -> min of a[l..r]
 *    SparseTable<MaxOp> mx(a);      mx.query(l, r)   -> max of a[l..r]
 *    SparseTable<GcdOp> g(a);       g.query(l, r)    -> gcd of a[l..r]
 *    SparseTable<AndOp>, SparseTable<OrOp>           -> bitwise and / or
 *    You can build several tables on the same array.
 *
 *    The O(1) trick only works for operations where counting an element
 *    TWICE doesn't matter: min(x, x) = x. That's true for min, max, gcd, and, or.
 *    It's NOT true for sum or xor. Use prefix sums for a fixed array, or the
 *    Fenwick add-on if there are updates.
 *
 *  HOW IT WORKS (short version)
 *    table[j][i] = answer for the 2^j elements starting at i.
 *    Any range [l, r] is covered by TWO overlapping blocks of size 2^k
 *    (k = largest power with 2^k <= length):
 *        [l, l + 2^k - 1]  and  [r - 2^k + 1, r]
 *    They overlap, but for min / max / gcd that's fine.
 *
 *    Classic uses: range min queries (RMQ), "longest subarray with gcd > 1"
 *    (binary search + sparse table), max of every window.
 * ============================================================
 */

/**************************** SPARSE TABLE ******************************/
struct MinOp { ll operator()(ll a, ll b) const { return min(a, b); } };
struct MaxOp { ll operator()(ll a, ll b) const { return max(a, b); } };
struct GcdOp { ll operator()(ll a, ll b) const { return __gcd(a, b); } };
struct AndOp { ll operator()(ll a, ll b) const { return a & b; } };
struct OrOp  { ll operator()(ll a, ll b) const { return a | b; } };

template <class Op>
struct SparseTable
{
    ll n;
    vector<vl> table;
    vector<int> lg;   // lg[x] = floor(log2(x))
    Op op;

    SparseTable(const vl &a) : n(a.size())
    {
        lg.assign(n + 1, 0);
        rep(i, 2, n + 1) lg[i] = lg[i / 2] + 1;
        ll K = lg[max(n, 1LL)] + 1;
        table.assign(K, vl(n));
        table[0] = a;
        rep(j, 1, K)
        {
            ll half = 1LL << (j - 1);
            for (ll i = 0; i + (1LL << j) <= n; i++)
                table[j][i] = op(table[j - 1][i], table[j - 1][i + half]);   // Two halves of size 2^(j-1)
        }
    }

    ll query(ll l, ll r)
    {
        ll k = lg[r - l + 1];
        return op(table[k][l], table[k][r - (1LL << k) + 1]);
    }
};
