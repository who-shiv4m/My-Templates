/*
 * ============================================================
 *  Competitive Programming Template (C++17 / GCC)
 * ============================================================
 *  NOTE: <bits/stdc++.h> and pbds (ordered_set) only work with
 *  the GCC compiler. That's what Codeforces, CodeChef, AtCoder
 *  etc. use. They won't work with MSVC (Visual Studio), or with
 *  the default Clang on macOS, unless you install GCC.
 *
 *  Local compile (with debug output turned on):
 *      g++ -std=c++17 -O2 -Dlocalenv template.cpp -o sol
 * ============================================================
 */

/****************** HEADER FILES ******************/
#include <bits/stdc++.h>                  // Includes the whole standard library in one line
#include <ext/pb_ds/assoc_container.hpp>  // Policy-based data structures (pbds), used for ordered_set below
#include <ext/pb_ds/tree_policy.hpp>
using namespace std;
using namespace __gnu_pbds;

/******************* TYPEDEFS ********************/
// Short names for common types so you type less in contests.
// Use long long (ll) by default: int overflows past ~2 * 10^9.
using ll  = long long;
using ull = unsigned long long;
using ld  = long double;           // More precise than double, for floating-point problems
using pl  = pair<ll, ll>;
using vl  = vector<ll>;
using vpl = vector<pl>;
using vvl = vector<vl>;            // 2D vector: vvl grid(n, vl(m));
using sl  = set<ll>;
using ml  = map<ll, ll>;

/******************* DEFINES *********************/
const ld PI = acosl(-1.0L);        // Exact value of pi up to long double precision

#define pb push_back
// WARNING: these two rename EVERY token named `f` or `s` in your code.
// p.f -> p.first and p.s -> p.second, which is handy, but a variable
// called `s` (e.g. string s) silently becomes `second`. It still compiles,
// but error messages will show `second` instead of `s`. Remove them if this confuses you.
#define f first
#define s second

// Loops
#define rep(i, k, j)  for (ll i = k; i < j; ++i)   // i goes k, k+1, ..., j-1   (j NOT included)
#define rrep(i, k, j) for (ll i = j; i >= k; --i)  // i goes j, j-1, ..., k     (both included!)

#define all(x) (x).begin(), (x).end()             // sort(all(v)) instead of sort(v.begin(), v.end())
#define revSort(x) sort((x).rbegin(), (x).rend()) // Sort in descending order
#define out(x) cout << (x) << '\n'                // Print one value followed by a newline
#define yes cout << "YES" << '\n'
#define no  cout << "NO"  << '\n'
#define nl '\n'                                   // Use '\n' instead of endl: endl flushes and is slow

#define pqM priority_queue<ll, vl, greater<ll>>   // Min-heap: top() is the SMALLEST element
                                                  // (a plain priority_queue<ll> is a max-heap)

// Hash map / set that is safe against anti-hash tests (see customHash below)
#define uml unordered_map<ll, ll, customHash>
#define usl unordered_set<ll, customHash>

// Fast input/output. Call once at the start of main.
// After this, DON'T mix cin/cout with scanf/printf.
// For interactive problems, flush after each query (cout << flush; or use endl).
#define fastIo() ios::sync_with_stdio(false); cin.tie(nullptr);

/********************* STRING METHODS *******************/
// Convert a whole string to UPPERCASE / lowercase, in place: cap(str); small(str);
inline void cap(string &str)   { transform(all(str), str.begin(), [](unsigned char c) { return toupper(c); }); }
inline void small(string &str) { transform(all(str), str.begin(), [](unsigned char c) { return tolower(c); }); }

/******************** DEBUG ********************/
// dbg(x) prints "x = <value>" to the error stream (cerr).
// It only works when you compile with -Dlocalenv (see the top of the file).
// On the judge it does nothing, so you can leave dbg(...) lines in your submission.
#ifdef localenv
#define dbg(x) cerr << #x << " = " << (x) << nl;
#else
#define dbg(x)
#endif

/*************** CUSTOM HASH FUNCTION ******************/
// unordered_map / unordered_set are O(1) on average, but people can craft
// tests that cause many collisions and make them O(n) per operation (TLE).
// This hash adds a random value chosen when the program starts,
// so those tests stop working. Use it through uml / usl above.
// Works for integer keys only (int, long long), not pairs or strings.
struct customHash
{
    static uint64_t splitmix64(uint64_t x)
    {
        x += 0x9e3779b97f4a7c15;
        x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9;
        x = (x ^ (x >> 27)) * 0x94d049bb133111eb;
        return x ^ (x >> 31);
    }

    size_t operator()(uint64_t x) const
    {
        static const uint64_t randomValue = chrono::steady_clock::now().time_since_epoch().count();
        return splitmix64(x + randomValue);
    }
};

/***************** OPERATOR OVERLOADS ******************/
// Read a whole vector at once: cin >> v;
// The vector must already have a size: vl v(n); cin >> v;
template <typename T>
istream &operator>>(istream &is, vector<T> &v)
{
    for (auto &it : v) is >> it;
    return is;
}

// Print a whole vector at once: cout << v << nl;  (also works with cerr and dbg)
// Elements are separated by spaces. No newline is added at the end.
template <typename T>
ostream &operator<<(ostream &os, const vector<T> &v)
{
    for (auto &it : v) os << it << " ";
    return os;
}

/***************** ORDERED SET (pbds) ******************/
// Works like set<T>, plus two extra O(log n) operations:
//   os.find_by_order(k) -> iterator to the k-th smallest element (0-indexed)
//   os.order_of_key(x)  -> number of elements strictly less than x
//
// Example:
//   ordered_set<ll> os;
//   os.insert(5); os.insert(1); os.insert(9);
//   *os.find_by_order(1)  -> 5
//   os.order_of_key(9)    -> 2
//
// Like set, it ignores duplicates. To allow duplicates (a multiset),
// store pairs {value, unique_id}: ordered_set<pl> ms; ms.insert({x, idx});
template <class T>
using ordered_set = tree<T, null_type, less<T>, rb_tree_tag, tree_order_statistics_node_update>;

/******************* CONSTANTS *******************/
const ll MOD  = 1e9 + 7;   // Common modulo in problems that ask for "answer mod 10^9+7"
const ll maxN = 1e6 + 5;   // Max array size. Change it to match the problem's constraints

/*************************** CODE HERE ***************************/
// Solve ONE test case inside letsGo(). main() calls it once per test case.

void letsGo()
{
    // ll n; cin >> n;
    // vl a(n); cin >> a;

}

/*************************** ENDS HERE ***************************/

int32_t main()
{
    fastIo();

    ll tc = 1;
    cin >> tc;   // If the problem has only ONE test case (no "t" in the input), comment out this line
    rep(i, 1, tc + 1)
    {
        // cout << "Case #" << i << ": ";   // For Google / Meta Hacker Cup style output (also handy for debugging)
        letsGo();
    }
    return 0;
}
