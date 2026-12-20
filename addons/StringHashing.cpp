/*
 * ============================================================
 *  String Hashing Add-on for the CP Template
 * ============================================================
 *  WHAT IT IS
 *    Turns any substring into a pair of numbers (its "hash") in O(1),
 *    after O(n) preprocessing. If two substrings have the same hash,
 *    they are (almost certainly) equal. Comparing two substrings
 *    normally takes O(length); with hashing it's O(1).
 *
 *    Used for: checking whether two substrings are equal, counting distinct
 *    substrings, finding a pattern in a text (like KMP), palindrome checks,
 *    and binary search on the longest common substring.
 *
 *  WHERE TO PUT IT
 *    Copy-paste this whole block into template.cpp, right AFTER:
 *        const ll maxN = 1e6 + 5;
 *    (If you also use the math add-on, the order between the two doesn't matter.)
 *    It needs ll, pl, vl, rep and customHash from the main template.
 *    It does NOT need the math add-on.
 *
 *  HOW TO USE IT
 *    Hashing hs(str);                         // O(n) preprocessing
 *    hs.get(l, r)        -> pair hash of str[l..r]   (0-indexed, both ends included)
 *    hs.key(l, r)        -> the same hash packed into ONE ll
 *                           (works directly with set<ll>, usl, uml, sort, ...)
 *    hs.full()           -> hash of the whole string
 *
 *    Example:
 *      Hashing hs("abacaba");
 *      hs.get(0, 2) == hs.get(4, 6)   -> true   ("aba" == "aba")
 *      hs.get(0, 1) == hs.get(1, 2)   -> false  ("ab" != "ba")
 *
 *    Comparing substrings of TWO DIFFERENT strings also works:
 *      Hashing a("hello"), b("yellow");
 *      a.get(1, 4) == b.get(1, 4)     -> true   ("ello" == "ello")
 *
 *  HOW IT WORKS (short version)
 *    A string is treated like a number written in base B:
 *        hash("abc") = 'a'*B^2 + 'b'*B + 'c'   (mod a big prime)
 *    Prefix hashes h[i] = hash of the first i characters, so:
 *        hash(str[l..r]) = h[r+1] - h[l] * B^(r-l+1)
 *    Two different primes are used (double hashing), so a false
 *    "equal" happens with probability about 1 in 10^18.
 *
 *  WHY A RANDOM BASE?
 *    With a fixed base (like 31), people can build strings that collide
 *    on purpose (anti-hash tests on Codeforces). A random base chosen when
 *    the program starts makes that impossible. The base is shared by every
 *    Hashing object, so hashes of different strings can still be compared.
 *
 *    Works for ANY characters: lowercase, uppercase, digits, symbols.
 * ============================================================
 */

/**************************** STRING HASHING ******************************/
ll randomBase(ll mod)
{
    static mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
    // Base must be bigger than every character value (up to 256), otherwise
    // different strings can easily get the same hash
    return uniform_int_distribution<ll>(1000, mod - 2)(rng);
}

struct Hashing
{
    static constexpr ll M1 = 1000000007, M2 = 1000000009;   // Two big primes
    inline static const ll B1 = randomBase(M1), B2 = randomBase(M2);

    ll n;
    vl h1, h2;   // h[i]  = hash of the first i characters
    vl p1, p2;   // p[i]  = B^i % M

    Hashing(const string &str) : n(str.size()), h1(n + 1, 0), h2(n + 1, 0), p1(n + 1, 1), p2(n + 1, 1)
    {
        rep(i, 0, n)
        {
            ll c = (unsigned char)str[i] + 1;   // Character value in [1, 256]; never 0, so "a" != "\0a"
            h1[i + 1] = (h1[i] * B1 + c) % M1;
            h2[i + 1] = (h2[i] * B2 + c) % M2;
            p1[i + 1] = p1[i] * B1 % M1;
            p2[i + 1] = p2[i] * B2 % M2;
        }
    }

    // Hash of str[l..r], 0-indexed, both ends included
    pl get(ll l, ll r) const
    {
        ll x = (h1[r + 1] - h1[l] * p1[r - l + 1]) % M1;
        ll y = (h2[r + 1] - h2[l] * p2[r - l + 1]) % M2;
        if (x < 0) x += M1;
        if (y < 0) y += M2;
        return {x, y};
    }

    // Same hash packed into one number (< 1.1e18, fits in ll)
    ll key(ll l, ll r) const
    {
        pl h = get(l, r);
        return h.first * M2 + h.second;
    }

    pl full() const { return n ? get(0, n - 1) : pl{0, 0}; }
};

/********************* HASHES FOR unordered_map / unordered_set *********************/
// The main template already has customHash (for integer keys) and uml / usl.
// These add safe hashing for pairs and vectors as keys.

// Hash for pair<T1, T2> where both are integers. Example: unordered_set<pl, pairHash>
struct pairHash
{
    template <class T1, class T2>
    size_t operator()(const pair<T1, T2> &p) const
    {
        uint64_t a = customHash{}((uint64_t)p.first);
        uint64_t b = customHash{}((uint64_t)p.second);
        return a ^ (b + 0x9e3779b97f4a7c15 + (a << 6) + (a >> 2));   // Combine the two hashes
    }
};

// Hash for vector<ll>. Example: unordered_map<vl, ll, vectorHash>
struct vectorHash
{
    size_t operator()(const vl &v) const
    {
        uint64_t h = v.size();
        for (auto &it : v)
            h ^= customHash{}((uint64_t)it) + 0x9e3779b97f4a7c15 + (h << 6) + (h >> 2);
        return h;
    }
};

// Short names
using uspl  = unordered_set<pl, pairHash>;        // unordered_set<pair<ll,ll>>
using umpl  = unordered_map<pl, ll, pairHash>;    // unordered_map<pair<ll,ll>, ll>
using usvl  = unordered_set<vl, vectorHash>;      // unordered_set<vector<ll>>
using umvl  = unordered_map<vl, ll, vectorHash>;  // unordered_map<vector<ll>, ll>

/*
 * EXAMPLES (put inside letsGo):
 *
 *   string str = "abacaba";
 *   Hashing hs(str);
 *
 *   // 1. Are two substrings equal?
 *   if (hs.get(0, 2) == hs.get(4, 6)) yes; else no;      // YES
 *
 *   // 2. Number of distinct substrings of length 3
 *   usl seen;                                            // uses ONE-ll keys
 *   for (ll i = 0; i + 3 <= hs.n; i++) seen.insert(hs.key(i, i + 2));
 *   out(seen.size());                                    // 4  ("aba", "bac", "aca", "cab")
 *
 *   // 3. Count how often each length-3 substring appears
 *   uml freq;
 *   for (ll i = 0; i + 3 <= hs.n; i++) freq[hs.key(i, i + 2)]++;
 *
 *   // 4. Is str[l..r] a palindrome? Hash the reversed string too.
 *   //    str[l..r] reversed is rev[n-1-r .. n-1-l]
 *   string rev(str.rbegin(), str.rend());
 *   Hashing hr(rev);
 *   ll n = str.size(), l = 0, r = 6;
 *   if (hs.get(l, r) == hr.get(n - 1 - r, n - 1 - l)) yes; // YES ("abacaba")
 */
