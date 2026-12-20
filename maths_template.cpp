/*
 * ============================================================
 *  Math Add-on for the CP Template   — SHIV4M AN4ND
 *  (modular arithmetic, nCr, sieve, number theory, prime test)
 * ============================================================
 *  WHERE TO PUT IT
 *    Online judges only accept ONE file, so copy-paste this whole block
 *    into template.cpp, right AFTER:
 *        const ll maxN = 1e6 + 5;
 *    It uses ll, vl, pl, rep, rrep, MOD and maxN from the main template.
 *
 *  SETUP: if you use nCr or the sieve, call these ONCE at the start of
 *  main(), before the test-case loop (NOT inside letsGo()):
 *
 *      int32_t main() {
 *          fastIo();
 *          precomputeInvFact();   // only if you use ncr / npr
 *          sieve();               // only if you use spf / primes / factorize
 *          ...
 *      }
 *
 *  Each one takes about O(maxN) once. Everything after that is fast.
 *
 * ------------------------------------------------------------
 *  1) MODULAR ARITHMETIC     ("print the answer modulo 10^9 + 7")
 * ------------------------------------------------------------
 *    addMod(a, b, MOD)     -> (a + b) % MOD
 *    subMod(a, b, MOD)     -> (a - b) % MOD, never negative
 *    mulMod(a, b, MOD)     -> (a * b) % MOD, no overflow (even for mod ~ 10^18)
 *    binPow(a, b, MOD)     -> a^b % MOD in O(log b)
 *    modInv(a, MOD)        -> inverse of a  (MOD must be PRIME)
 *    divMod(a, b, MOD)     -> (a / b) % MOD (MOD must be PRIME)
 *    modInvAny(a, m)       -> inverse of a for ANY m (needs gcd(a, m) == 1), -1 if none
 *
 *    - addMod / subMod expect a and b to already be in [0, MOD).
 *    - 1e9+7 and 998244353 are both prime. Change MOD in the main template if needed.
 *
 * ------------------------------------------------------------
 *  2) COMBINATORICS          (needs precomputeInvFact())
 * ------------------------------------------------------------
 *    ncr(n, r)     -> n choose r          (pick r out of n, order doesn't matter)
 *    npr(n, r)     -> n! / (n - r)!       (pick r out of n, order matters)
 *    Works for 0 <= n <= maxN.
 *
 * ------------------------------------------------------------
 *  3) SIEVE                   (needs sieve())
 * ------------------------------------------------------------
 *    spf[x]        -> smallest prime factor of x  (for 2 <= x <= maxN)
 *    primes        -> all primes up to maxN, in increasing order
 *    isPrimeSmall(x)-> O(1) prime check for x <= maxN
 *
 * ------------------------------------------------------------
 *  4) NUMBER THEORY
 * ------------------------------------------------------------
 *    factorize(x)  -> prime factors as {prime, power} pairs.
 *                     360 -> {{2,3}, {3,2}, {5,1}}   (360 = 2^3 * 3^2 * 5)
 *                     O(log x) if x <= maxN and sieve() was called,
 *                     otherwise O(sqrt x) trial division.
 *    divisors(x)   -> all divisors of x, sorted.   12 -> {1, 2, 3, 4, 6, 12}   O(sqrt x)
 *    countDivisors(x), sumDivisors(x)              -> from the factorization
 *    phi(x)        -> Euler's totient: how many k in [1, x] have gcd(k, x) == 1
 *    extGcd(a, b, x, y) -> returns g = gcd(a, b) and fills x, y with a*x + b*y = g
 *    lcmSafe(a, b) -> lcm without overflowing in the middle step
 *
 * ------------------------------------------------------------
 *  5) BIG NUMBERS (up to ~10^18)
 * ------------------------------------------------------------
 *    isPrime(x)    -> Miller-Rabin, always correct for 64-bit x. About 7 * log(x) steps
 *    factorBig(x)  -> prime factors of x up to 10^18 (Pollard's rho), sorted, with repeats.
 *                     factorBig(12) -> {2, 2, 3}
 * ============================================================
 */

/************** MODULAR ARITHMETIC HELPERS ***************/
// (a * b) % mod. __int128 means a * b can't overflow, even when mod is close to 10^18
inline ll mulMod(ll a, ll b, ll mod) { return (__int128)a * b % mod; }
inline ll addMod(ll a, ll b, ll mod) { return (a + b) % mod; }
inline ll subMod(ll a, ll b, ll mod) { return ((a - b) % mod + mod) % mod; }

// Fast power: a^b % mod in O(log b).   Idea: a^13 = a^8 * a^4 * a^1  (13 = 1101 in binary)
ll binPow(ll a, ll b, ll mod)
{
    ll ans = 1 % mod;              // "1 % mod" so the answer is 0 when mod == 1
    a = ((a % mod) + mod) % mod;   // Makes negative a positive
    while (b > 0)
    {
        if (b & 1) ans = mulMod(ans, a, mod);
        a = mulMod(a, a, mod);
        b >>= 1;
    }
    return ans;
}

// Inverse of a (the x with a*x % mod == 1). Fermat's little theorem: a^(mod-2), mod PRIME
ll modInv(ll a, ll mod) { return binPow(a, mod - 2, mod); }
ll divMod(ll a, ll b, ll mod) { return mulMod(a, modInv(b, mod), mod); }

/***************** NUMBER THEORY BASICS ******************/
// Extended Euclid: returns gcd(a, b) and finds x, y with a*x + b*y = gcd(a, b)
ll extGcd(ll a, ll b, ll &x, ll &y)
{
    if (b == 0) { x = 1, y = 0; return a; }
    ll x1, y1;
    ll g = extGcd(b, a % b, x1, y1);
    x = y1;
    y = x1 - (a / b) * y1;
    return g;
}

// Inverse modulo ANY m (prime or not). Exists only when gcd(a, m) == 1, otherwise -1
ll modInvAny(ll a, ll m)
{
    ll x, y;
    ll g = extGcd(((a % m) + m) % m, m, x, y);
    if (g != 1) return -1;
    return ((x % m) + m) % m;
}

ll lcmSafe(ll a, ll b) { return a / __gcd(a, b) * b; }   // Divide first, so a*b never overflows on its own

/***************** COMBINATORICS ******************/
ll fact[maxN + 1], invFact[maxN + 1];

// Call ONCE at the start of main()
void precomputeInvFact()
{
    fact[0] = 1;
    rep(i, 1, maxN + 1) fact[i] = mulMod(i, fact[i - 1], MOD);
    // Only ONE slow inverse is needed: 1/i! = (i+1) * 1/(i+1)!
    invFact[maxN] = modInv(fact[maxN], MOD);
    rrep(i, 0, maxN - 1) invFact[i] = mulMod(i + 1, invFact[i + 1], MOD);
}

ll ncr(ll N, ll r)
{
    if (r < 0 || r > N || N < 0) return 0;
    return mulMod(mulMod(fact[N], invFact[r], MOD), invFact[N - r], MOD);
}

ll npr(ll N, ll r)
{
    if (r < 0 || r > N || N < 0) return 0;
    return mulMod(fact[N], invFact[N - r], MOD);
}

/***************** SIEVE ******************/
// Linear sieve: every number is crossed out exactly once, by its smallest prime factor. O(maxN)
vector<int> spf;   // spf[x] = smallest prime factor of x (0 and 1 stay 0)
vector<int> primes;

// Call ONCE at the start of main()
void sieve()
{
    spf.assign(maxN + 1, 0);
    rep(i, 2, maxN + 1)
    {
        if (spf[i] == 0) { spf[i] = i; primes.push_back(i); }   // Nobody crossed i out, so i is prime
        for (int p : primes)
        {
            if (p > spf[i] || (ll)p * i > maxN) break;
            spf[p * i] = p;
        }
    }
}

bool isPrimeSmall(ll x) { return x >= 2 && x <= maxN && spf[x] == x; }

/***************** FACTORIZATION & DIVISORS ******************/
// Prime factors as {prime, power}, smallest prime first
vector<pl> factorize(ll x)
{
    vector<pl> res;
    if (x <= maxN && !spf.empty())   // Fast path: keep dividing by the smallest prime factor
    {
        while (x > 1)
        {
            ll p = spf[x], c = 0;
            while (x % p == 0) x /= p, c++;
            res.push_back({p, c});
        }
        return res;
    }
    for (ll p = 2; p * p <= x; p++)   // Slow path: trial division up to sqrt(x)
    {
        if (x % p) continue;
        ll c = 0;
        while (x % p == 0) x /= p, c++;
        res.push_back({p, c});
    }
    if (x > 1) res.push_back({x, 1});   // Whatever is left is one big prime
    return res;
}

// All divisors, sorted. Divisors come in pairs (d, x/d), so we only go up to sqrt(x)
vl divisors(ll x)
{
    vl small, big;
    for (ll d = 1; d * d <= x; d++)
    {
        if (x % d) continue;
        small.push_back(d);
        if (d != x / d) big.push_back(x / d);
    }
    reverse(big.begin(), big.end());
    small.insert(small.end(), big.begin(), big.end());
    return small;
}

// x = p1^a1 * p2^a2 * ...  ->  (a1 + 1) * (a2 + 1) * ...
ll countDivisors(ll x)
{
    ll res = 1;
    for (auto [p, c] : factorize(x)) res *= (c + 1);
    return res;
}

// Sum of divisors: product of (1 + p + p^2 + ... + p^c)
ll sumDivisors(ll x)
{
    ll res = 1;
    for (auto [p, c] : factorize(x))
    {
        ll term = 1, pw = 1;
        rep(i, 0, c) { pw *= p; term += pw; }
        res *= term;
    }
    return res;
}

// Euler's totient: phi(x) = x * product of (1 - 1/p) over primes p dividing x
ll phi(ll x)
{
    ll res = x;
    for (auto [p, c] : factorize(x)) res = res / p * (p - 1);
    return res;
}

/***************** BIG PRIMES (up to ~10^18) ******************/
// Miller-Rabin. With these 7 bases it is ALWAYS correct for every 64-bit number
bool isPrime(ll x)
{
    if (x < 2) return false;
    for (ll p : {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37})
    {
        if (x % p == 0) return x == p;
    }
    ll d = x - 1, r = 0;
    while (d % 2 == 0) d /= 2, r++;   // x - 1 = d * 2^r with d odd
    for (ll a : {2, 325, 9375, 28178, 450775, 9780504, 1795265022})
    {
        ll y = binPow(a % x, d, x);
        if (y == 0 || y == 1 || y == x - 1) continue;
        bool composite = true;
        rep(i, 1, r)
        {
            y = mulMod(y, y, x);
            if (y == x - 1) { composite = false; break; }
        }
        if (composite) return false;
    }
    return true;
}

// Pollard's rho: finds SOME non-trivial factor of a composite x
ll pollardRho(ll x)
{
    if (x % 2 == 0) return 2;
    static mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
    while (true)
    {
        ll c = rng() % (x - 1) + 1, y = rng() % x, z = y, g = 1;
        auto nxt = [&](ll v) { return (mulMod(v, v, x) + c) % x; };
        while (g == 1)
        {
            y = nxt(y);
            z = nxt(nxt(z));
            g = __gcd(abs(y - z), x);
        }
        if (g != x) return g;
    }
}

// All prime factors of x (up to ~10^18), sorted, with repeats: 12 -> {2, 2, 3}
vl factorBig(ll x)
{
    if (x <= 1) return {};
    if (isPrime(x)) return {x};
    ll d = pollardRho(x);
    vl a = factorBig(d), b = factorBig(x / d);
    a.insert(a.end(), b.begin(), b.end());
    sort(a.begin(), a.end());
    return a;
}
