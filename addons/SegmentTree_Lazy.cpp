/*
 * ============================================================
 *  Lazy Segment Tree Add-on for the CP Template   — SHIV4M AN4ND
 * ============================================================
 *  WHAT IT IS
 *    An array that supports BOTH of these in O(log n):
 *      - update a whole range  (e.g. add 5 to every element in [l, r])
 *      - query a whole range   (e.g. sum / min / max of [l, r])
 *    A normal array would take O(n) for each of these.
 *
 *  WHERE TO PUT IT
 *    Copy-paste this whole block into template.cpp, right AFTER:
 *        const ll maxN = 1e6 + 5;
 *    It only needs ll and vl from the main template.
 *
 *  HOW TO USE IT   (all indices are 0-indexed, both ends included)
 *    vl a(n); cin >> a;
 *    segTree st(a);           // Build from an array, O(n)
 *    segTree st(n);           // Or: n zeros
 *
 *    st.update(l, r, x);      // Range update on a[l..r]
 *    st.query(l, r);          // Range answer for a[l..r]
 *    st.set(i, x);            // a[i] = x
 *    st.get(i);               // value of a[i]
 *
 *  CHANGING IT FOR YOUR PROBLEM
 *    Only edit the 4 things inside "CHANGE THESE" in the struct.
 *    The default is: range ADD, range SUM.
 *    Copy one of these recipes over them for other problems:
 *
 *    1) Range add, range sum          (default)
 *         NEUTRAL = 0
 *         merge:   return a + b;
 *         applyNode:   seg[idx] += len * val;
 *         combine: return oldTag + newTag;
 *
 *    2) Range add, range MIN          (for MAX: LLONG_MIN and max)
 *         NEUTRAL = LLONG_MAX
 *         merge:   return min(a, b);
 *         applyNode:   seg[idx] += val;
 *         combine: return oldTag + newTag;
 *
 *    3) Range ASSIGN (set all to x), range sum
 *         NEUTRAL = 0
 *         merge:   return a + b;
 *         applyNode:   seg[idx] = len * val;
 *         combine: return newTag;          // the newer assignment wins
 *
 *    4) Range ASSIGN, range MIN       (for MAX: LLONG_MIN and max)
 *         NEUTRAL = LLONG_MAX
 *         merge:   return min(a, b);
 *         applyNode:   seg[idx] = val;
 *         combine: return newTag;
 *
 *  HOW LAZY PROPAGATION WORKS (short version)
 *    When an update covers a node's whole range, we fix that node's value
 *    right away and leave a "tag" (a note) saying "my children still need
 *    this update". The note is only passed down (push) when we visit
 *    the children later. That's why updates stay O(log n).
 * ============================================================
 */

/**************************** LAZY SEGMENT TREE ******************************/
struct segTree
{
    /* ===================== CHANGE THESE ===================== */

    // Answer for an EMPTY range: it must not change the result when merged.
    // sum -> 0,  min -> LLONG_MAX,  max -> LLONG_MIN,  xor -> 0,  gcd -> 0
    static constexpr ll NEUTRAL = 0;

    // Combine the answers of two halves
    ll merge(ll a, ll b) { return a + b; }

    // What an update of `val` does to a node covering `len` elements
    void applyNode(ll idx, ll len, ll val) { seg[idx] += len * val; }

    // A node already has a pending tag `oldTag`, and a new update `newTag` arrives.
    // Return ONE tag that means "do oldTag, then newTag"
    ll combine(ll oldTag, ll newTag) { return oldTag + newTag; }

    /* ======================================================== */

    ll n;
    vl seg;             // seg[idx] = answer for this node's range (always up to date)
    vl tag;             // pending update for this node's CHILDREN
    vector<char> has;   // has[idx] = 1 if tag[idx] is pending
                        // (a separate flag, so a tag of 0 is allowed, e.g. "assign 0")

    segTree(const vl &a) : n(a.size()), seg(4 * max(n, 1LL), NEUTRAL), tag(4 * max(n, 1LL)), has(4 * max(n, 1LL), 0)
    {
        if (n) build(a, 0, 0, n - 1);
    }
    segTree(ll size) : segTree(vl(size, 0)) {}

    /* --------------- Functions you call --------------- */
    void update(ll l, ll r, ll val) { if (l <= r) update(0, 0, n - 1, l, r, val); }
    ll query(ll l, ll r) { return l <= r ? query(0, 0, n - 1, l, r) : NEUTRAL; }
    void set(ll pos, ll val) { set(0, 0, n - 1, pos, val); }
    ll get(ll pos) { return query(pos, pos); }

    /* --------------- Internal helpers --------------- */
    ll left(ll idx) { return 2 * idx + 1; }
    ll right(ll idx) { return 2 * idx + 2; }

    void pull(ll idx) { seg[idx] = merge(seg[left(idx)], seg[right(idx)]); }

    void build(const vl &a, ll idx, ll low, ll high)
    {
        if (low == high) { seg[idx] = a[low]; return; }
        ll mid = (low + high) / 2;
        build(a, left(idx), low, mid);
        build(a, right(idx), mid + 1, high);
        pull(idx);
    }

    // Apply an update to a whole node: fix its value and save a tag for its children
    void applyTag(ll idx, ll low, ll high, ll val)
    {
        applyNode(idx, high - low + 1, val);
        if (low != high)
        {
            tag[idx] = has[idx] ? combine(tag[idx], val) : val;
            has[idx] = 1;
        }
    }

    // Pass this node's pending tag down to its two children
    void push(ll idx, ll low, ll high)
    {
        if (!has[idx]) return;
        ll mid = (low + high) / 2;
        applyTag(left(idx), low, mid, tag[idx]);
        applyTag(right(idx), mid + 1, high, tag[idx]);
        has[idx] = 0;
    }

    void update(ll idx, ll low, ll high, ll ql, ll qr, ll val)
    {
        if (qr < low || high < ql) return;                                      // No overlap
        if (ql <= low && high <= qr) { applyTag(idx, low, high, val); return; } // Full overlap
        push(idx, low, high);                                                   // Partial overlap
        ll mid = (low + high) / 2;
        update(left(idx), low, mid, ql, qr, val);
        update(right(idx), mid + 1, high, ql, qr, val);
        pull(idx);
    }

    ll query(ll idx, ll low, ll high, ll ql, ll qr)
    {
        if (qr < low || high < ql) return NEUTRAL;
        if (ql <= low && high <= qr) return seg[idx];
        push(idx, low, high);
        ll mid = (low + high) / 2;
        return merge(query(left(idx), low, mid, ql, qr),
                     query(right(idx), mid + 1, high, ql, qr));
    }

    void set(ll idx, ll low, ll high, ll pos, ll val)
    {
        if (low == high) { seg[idx] = val; return; }
        push(idx, low, high);
        ll mid = (low + high) / 2;
        if (pos <= mid) set(left(idx), low, mid, pos, val);
        else set(right(idx), mid + 1, high, pos, val);
        pull(idx);
    }
};

/*
 * EXAMPLE (put inside letsGo):
 *
 *   ll n, q; cin >> n >> q;
 *   vl a(n); cin >> a;
 *   segTree st(a);
 *   while (q--)
 *   {
 *       ll type, l, r; cin >> type >> l >> r;
 *       l--, r--;                                  // If the input is 1-indexed
 *       if (type == 1) { ll x; cin >> x; st.update(l, r, x); }
 *       else out(st.query(l, r));
 *   }
 */
