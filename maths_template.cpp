/*
 * ============================================================
 *  Math Add-on for the CP Template
 *  (modular arithmetic + nCr)
 * ============================================================
 *  WHAT IT IS
 *    Many problems say "print the answer modulo 10^9 + 7" because the
 *    real answer is too big to store. These helpers do + - * / and
 *    powers under a modulo, and compute nCr ("n choose r") quickly.
 *
 *  WHERE TO PUT IT
 *    This is NOT a separate file you #include. Online judges only accept
 *    ONE file, so copy-paste this whole block into template.cpp,
 *    right AFTER this line:
 *
 *        const ll maxN = 1e6 + 5;
 *
 *    It must come after that line because it uses ll, rep, rrep, MOD and
 *    maxN, which are all defined earlier in the main template.
 *
 *  HOW TO USE IT
 *    1. Basic operations (no setup needed):
 *         addMod(a, b, MOD)   -> (a + b) % MOD
 *         subMod(a, b, MOD)   -> (a - b) % MOD, never negative
 *         mulMod(a, b, MOD)   -> (a * b) % MOD, no overflow
 *         binPow(a, b, MOD)   -> a^b % MOD in O(log b)
 *         divMod(a, b, MOD)   -> (a / b) % MOD   (MOD must be prime)
 *
 *    2. nCr: call precomputeInvFact() ONCE at the start of main(),
 *       before the test-case loop (NOT inside letsGo()):
 *
 *         int32_t main() {
 *             fastIo();
 *             precomputeInvFact();   // <-- add this line
 *             ll tc = 1; cin >> tc;
 *             ...
 *         }
 *
 *       Then inside letsGo():  ncr(5, 2) -> 10
 *       It takes O(maxN) once, then every ncr() call is O(1).
 *
 *  THINGS TO KNOW
 *    - addMod / subMod expect a and b to already be in [0, MOD).
 *      If a value could be negative or huge, do ((x % MOD) + MOD) % MOD first.
 *    - divMod and modInv use Fermat's little theorem, so MOD must be prime
 *      (1e9+7 and 998244353 both are) and b must not be a multiple of MOD.
 *    - ncr(N, r) works for 0 <= N <= maxN. If N can be bigger,
 *      increase maxN in the main template.
 *    - If the problem uses 998244353, just change the MOD line in the
 *      main template. Everything here uses it automatically.
 * ============================================================
 */

/************** MODULAR ARITHMETIC HELPERS ***************/
// (a * b) % mod. Uses __int128 so a * b can't overflow, even when mod is close to 10^18
inline ll mulMod(ll a, ll b, ll mod) { return (__int128)a * b % mod; }
inline ll addMod(ll a, ll b, ll mod) { return (a + b) % mod; }
inline ll subMod(ll a, ll b, ll mod) { return ((a - b) % mod + mod) % mod; }

// Fast power (binary exponentiation): a^b % mod in O(log b)
// Idea: a^13 = a^8 * a^4 * a^1  (13 = 1101 in binary)
ll binPow(ll a, ll b, ll mod)
{
    ll ans = 1 % mod;              // "1 % mod" so the answer is 0 when mod == 1
    a = ((a % mod) + mod) % mod;   // Makes negative a positive
    while (b > 0)
    {
        if (b & 1) ans = mulMod(ans, a, mod);   // If the current bit is 1, multiply it in
        a = mulMod(a, a, mod);                  // a, a^2, a^4, a^8, ...
        b >>= 1;
    }
    return ans;
}

// Modular inverse: the x where (a * x) % mod == 1. Lets you "divide" under a modulo.
// Fermat's little theorem: a^(mod-2) is the inverse of a, when mod is prime.
ll modInv(ll a, ll mod) { return binPow(a, mod - 2, mod); }

// (a / b) % mod  =  a * inverse(b) % mod
ll divMod(ll a, ll b, ll mod) { return mulMod(a, modInv(b, mod), mod); }

/***************** COMBINATORICS ******************/
// fact[i]    = i! % MOD
// invFact[i] = inverse of i! % MOD
ll fact[maxN + 1], invFact[maxN + 1];

// Call ONCE at the start of main()
void precomputeInvFact()
{
    fact[0] = 1;
    rep(i, 1, maxN + 1) fact[i] = mulMod(i, fact[i - 1], MOD);

    // Only ONE slow inverse is needed. The rest follow from
    // 1/(i)! = (i+1) * 1/(i+1)!, going backwards.
    invFact[maxN] = modInv(fact[maxN], MOD);
    rrep(i, 0, maxN - 1) invFact[i] = mulMod(i + 1, invFact[i + 1], MOD);
}

// nCr = N! / (r! * (N-r)!): number of ways to pick r items out of N
ll ncr(ll N, ll r)
{
    if (r < 0 || r > N || N < 0) return 0;
    return mulMod(mulMod(fact[N], invFact[r], MOD), invFact[N - r], MOD);
}

// nPr = N! / (N-r)!: number of ways to pick r items out of N when ORDER matters
ll npr(ll N, ll r)
{
    if (r < 0 || r > N || N < 0) return 0;
    return mulMod(fact[N], invFact[N - r], MOD);
}
