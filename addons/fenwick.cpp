/*
 * ============================================================
 *  Fenwick Tree (BIT) Add-on for the CP Template   — SHIV4M AN4ND
 * ============================================================
 *  WHAT IT IS
 *    An array that supports, in O(log n):
 *      - add a value to one element
 *      - sum of any range
 *    Same job as a sum segment tree, but much shorter and faster.
 *    Use the segment tree add-on when you need min / max / assign.
 *
 *    Real-life picture: a shop's daily sales. "Add 500 to Tuesday's
 *    sales" and "total sales from Monday to Friday", both instantly.
 *
 *    Used for: prefix sums with updates, counting inversions,
 *    "how many earlier elements are smaller than me", order statistics.
 *
 *  WHERE TO PUT IT
 *    Copy-paste this whole block into template.cpp, right AFTER:
 *        const ll maxN = 1e6 + 5;
 *    It only needs ll, vl and rep from the main template.
 *    All indices you pass are 0-indexed (it handles 1-indexing internally).
 *
 * ------------------------------------------------------------
 *  1) BIT    (point update, range sum)
 * ------------------------------------------------------------
 *    BIT b(n);              // n zeros
 *    BIT b(a);              // Build from an array in O(n)
 *    b.add(i, x);           // a[i] += x
 *    b.set(i, x);           // a[i] = x
 *    b.sum(r);              // a[0] + ... + a[r]   (prefix sum)
 *    b.sum(l, r);           // a[l] + ... + a[r]
 *    b.get(i);              // a[i]
 *    b.lowerBound(k);       // Smallest i with sum(i) >= k (n if none).
 *                           // Only valid when all values are NON-negative.
 *
 *    Counting trick (values in [0, MAXV)):
 *        BIT cnt(MAXV);
 *        cnt.add(x, 1);              // Insert x
 *        cnt.sum(x - 1);             // How many inserted values are < x
 *        cnt.lowerBound(k)           // k-th smallest inserted value (1-indexed k)
 *
 * ------------------------------------------------------------
 *  2) RangeBIT    (range update, range sum)
 * ------------------------------------------------------------
 *    RangeBIT rb(n);   or   RangeBIT rb(a);
 *    rb.add(l, r, x);       // a[l..r] += x
 *    rb.sum(l, r);          // a[l] + ... + a[r]
 *    rb.get(i);             // a[i]
 *
 *  HOW IT WORKS (short version)
 *    Box i (1-indexed) stores the sum of the last (i & -i) elements ending at i.
 *    i & -i is the lowest set bit of i, e.g. 12 = 1100 -> 4, so box 12 holds a[9..12].
 *    A prefix sum jumps i -= i & -i (at most log n boxes);
 *    an update jumps i += i & -i (at most log n boxes).
 * ============================================================
 */

/**************************** FENWICK TREE ******************************/
struct BIT
{
    ll n;
    vl tree;   // 1-indexed inside

    BIT(ll size) : n(size), tree(size + 1, 0) {}

    BIT(const vl &a) : n(a.size()), tree(a.size() + 1, 0)
    {
        rep(i, 1, n + 1)   // O(n) build: push each box's value to its parent box
        {
            tree[i] += a[i - 1];
            ll par = i + (i & -i);
            if (par <= n) tree[par] += tree[i];
        }
    }

    void add(ll i, ll x) { for (++i; i <= n; i += i & -i) tree[i] += x; }

    ll sum(ll r)   // a[0..r]
    {
        ll res = 0;
        for (++r; r > 0; r -= r & -r) res += tree[r];
        return res;
    }

    ll sum(ll l, ll r) { return l > r ? 0 : sum(r) - (l ? sum(l - 1) : 0); }
    ll get(ll i) { return sum(i, i); }
    void set(ll i, ll x) { add(i, x - get(i)); }

    // Smallest i with sum(i) >= k. Binary lifting over the tree in O(log n)
    ll lowerBound(ll k)
    {
        if (k <= 0) return 0;
        ll pos = 0, step = 1;
        while (step * 2 <= n) step *= 2;
        for (; step > 0; step /= 2)
        {
            if (pos + step <= n && tree[pos + step] < k)
            {
                pos += step;
                k -= tree[pos];
            }
        }
        return pos;   // 0-indexed answer (equals n if the total is < k)
    }
};

/**************************** RANGE-UPDATE FENWICK ******************************/
// Uses two BITs. The prefix sum up to r is  b1.sum(r) * (r+1) - b2.sum(r)
struct RangeBIT
{
    ll n;
    BIT b1, b2;

    RangeBIT(ll size) : n(size), b1(size), b2(size) {}
    RangeBIT(const vl &a) : RangeBIT((ll)a.size()) { rep(i, 0, n) add(i, i, a[i]); }

    void add(ll l, ll r, ll x)
    {
        if (l > r) return;
        b1.add(l, x);
        b2.add(l, x * l);
        if (r + 1 < n) { b1.add(r + 1, -x); b2.add(r + 1, -x * (r + 1)); }
    }

    ll prefix(ll r) { return r < 0 ? 0 : b1.sum(r) * (r + 1) - b2.sum(r); }
    ll sum(ll l, ll r) { return l > r ? 0 : prefix(r) - prefix(l - 1); }
    ll get(ll i) { return sum(i, i); }
};
