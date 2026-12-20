<div align="center">

# ⚡ My Templates: C++ for Competitive Programming

**A clean, beginner-friendly C++ template plus tested paste-in add-ons for the algorithms you'll need most.**

![C++17](https://img.shields.io/badge/C%2B%2B-17-blue?logo=cplusplus)
![GCC](https://img.shields.io/badge/compiler-GCC-orange)
![License](https://img.shields.io/badge/license-MIT-green)

Made by **Shivam Anand** · [@who-shiv4m](https://github.com/who-shiv4m)

</div>

---

## 📑 Contents

1. [Why use this?](#-why-use-this)
2. [What's in the repo](#-whats-in-the-repo)
3. [Requirements](#-requirements)
4. [Quick start (5 minutes)](#-quick-start-5-minutes)
5. [The main template, explained](#-the-main-template-explained)
6. [Using add-ons](#-using-add-ons)
7. [Add-on reference](#-add-on-reference)
8. [Stress testing: finding why you get WA](#-stress-testing-finding-why-you-get-wa)
9. [Tips for contests](#-tips-for-contests)
10. [FAQ](#-faq)
11. [Contributing](#-contributing)
12. [License](#-license)

---

## 💡 Why use this?

- **Beginner-friendly.** Every file starts with a comment that explains *what* it does, *where* to put it and *how* to use it, with a real example.
- **Tested.** Every add-on was checked against a brute-force solution on thousands of random tests.
- **Contest-safe.** Hash maps resist anti-hash hacks, string hashing uses a random base, and DFS and LCA don't overflow the stack on deep trees.
- **Copy-paste friendly.** Judges accept one file, so every add-on is a self-contained block you paste in when you need it.

---

## 📂 What's in the repo

```
My-Templates/
├── mainTemplate.cpp        ← start every problem from this
├── addons/                 ← paste these INTO mainTemplate.cpp when needed
│   ├── math_template.cpp
│   ├── string_hashing.cpp
│   ├── segment_tree.cpp
│   ├── trie.cpp
│   ├── dsu.cpp
│   ├── fenwick.cpp
│   ├── graph.cpp
│   ├── lca.cpp
│   └── sparse_table.cpp
└── tools/                  ← separate programs for debugging (NOT pasted in)
    ├── gen.cpp
    ├── stress.sh
    └── stress.bat
```

---

## 🛠 Requirements

You need the **GCC** compiler (`g++`), with C++17 or newer.

| OS | How to get GCC |
|---|---|
| **Windows** | Install [MSYS2](https://www.msys2.org/), then run `pacman -S mingw-w64-ucrt-x86_64-gcc` and add `C:\msys64\ucrt64\bin` to your PATH |
| **Linux** | `sudo apt install g++` (Ubuntu/Debian) |
| **macOS** | `brew install gcc`, then use `g++-14` (or whichever version it installs). The default `g++` on a Mac is actually Clang |

Check it works:

```bash
g++ --version
```

> **Why GCC only?** `<bits/stdc++.h>` and `ordered_set` (pbds) are GCC features. Codeforces, CodeChef, AtCoder and most judges use GCC, so this is the right choice for contests.

---

## 🚀 Quick start (5 minutes)

**1. Get the files**

```bash
git clone https://github.com/who-shiv4m/My-Templates.git
```

Or click **Code → Download ZIP** on this page.

**2. Make a copy for your problem**

Copy `mainTemplate.cpp` and rename the copy to something like `A.cpp`.

**3. Write your solution inside `letsGo()`**

`letsGo()` solves **one** test case. `main()` already reads the number of test cases and calls `letsGo()` once for each.

```cpp
void letsGo()
{
    ll n; cin >> n;
    vl a(n); cin >> a;               // reads all n numbers at once
    out(*max_element(all(a)));       // prints the answer and a newline
}
```

**4. Only one test case?**

If the input has no `t` at the start, comment out one line in `main()`:

```cpp
// cin >> tc;
```

**5. Compile and run**

```bash
g++ -std=c++17 -O2 A.cpp -o A
./A            # Windows: A.exe
```

To see your `dbg(...)` output while testing locally:

```bash
g++ -std=c++17 -O2 -Dlocalenv A.cpp -o A
```

---

## 📘 The main template, explained

### Short type names

| Name | Means | Example |
|---|---|---|
| `ll` | `long long` | `ll x = 1e18;` |
| `ull`, `ld` | `unsigned long long`, `long double` | |
| `pl` | `pair<ll, ll>` | `pl p = {1, 2};` |
| `vl` | `vector<ll>` | `vl a(n);` |
| `vpl` | `vector<pl>` | `vpl edges;` |
| `vvl` | `vector<vl>` (2D) | `vvl grid(n, vl(m, 0));` |
| `sl`, `ml` | `set<ll>`, `map<ll, ll>` | `ml freq;` |

> Use `ll` by default: `int` overflows past about 2 × 10⁹, and that causes a lot of wrong answers.

### Macros

| Macro | What it does | Example |
|---|---|---|
| `rep(i, a, b)` | `i = a, a+1, …, b-1` (**b not included**) | `rep(i, 0, n)` |
| `rrep(i, a, b)` | `i = b, b-1, …, a` (**both included**) | `rrep(i, 0, n - 1)` |
| `all(x)` | `x.begin(), x.end()` | `sort(all(a));` |
| `revSort(x)` | sort in descending order | `revSort(a);` |
| `pb` | `push_back` | `a.pb(5);` |
| `f`, `s` | `.first`, `.second` | `p.f + p.s` |
| `out(x)` | print `x` and a newline | `out(ans);` |
| `yes`, `no` | print `YES` / `NO` | `if (ok) yes; else no;` |
| `nl` | `'\n'` (faster than `endl`) | `cout << x << nl;` |
| `pqM` | min-heap of `ll` | `pqM pq;` |
| `uml`, `usl` | hack-safe `unordered_map<ll,ll>` / `unordered_set<ll>` | `uml cnt;` |

> ⚠️ `f` and `s` rename **every** token called `f` or `s`. A variable named `s` silently becomes `second`. It still compiles, but error messages may look strange. Delete those two lines if they bother you.

### Reading and printing vectors

```cpp
vl a(n);
cin >> a;          // reads n numbers (the size must be set first)
cout << a << nl;   // prints "1 2 3 "
```

### Debugging with `dbg`

```cpp
dbg(x);     // prints:  x = 42
dbg(a);     // prints:  a = 1 2 3
```

It only prints when you compile with `-Dlocalenv`, so you can **leave `dbg` lines in your submission**: they do nothing on the judge.

### `ordered_set`: a set that knows positions

```cpp
ordered_set<ll> os;
os.insert(5); os.insert(1); os.insert(9);
*os.find_by_order(1);   // 5  → the element at index 1 (0-indexed)
os.order_of_key(9);     // 2  → how many elements are < 9
```

Duplicates are ignored, as in `set`. For a multiset, store pairs: `ordered_set<pl>` with `{value, index}`.

### Notes section

Above `letsGo()` there are spaces for **Problem Statement, Constraints, Observations, Edge Cases** and **Claims**. Writing two lines there before you code saves time on hard problems. The `//^ //? //! //&` markers are colored by the VS Code extension [Better Comments](https://marketplace.visualstudio.com/items?itemName=aaron-bond.better-comments).

---

## 🧩 Using add-ons

Judges accept **one file**, so add-ons are **copy-pasted**, not `#include`d.

**Step 1.** Open the add-on, for example `addons/dsu.cpp`, and copy everything.

**Step 2.** In your copy of `mainTemplate.cpp`, paste it **right after** this line:

```cpp
const ll maxN = 1e6 + 5;
```

**Step 3.** Some add-ons need a setup call, **once**, at the start of `main()`:

```cpp
int32_t main()
{
    fastIo();
    precomputeInvFact();   // only if you use ncr / npr          (math)
    sieve();               // only if you use spf / primes       (math)

    ll tc = 1;
    cin >> tc;
    ...
}
```

That's it. You can paste in as many add-ons as you need, in any order. **None of them depend on each other.**

> ⚠️ `graph.cpp` defines `INF`, `dx` and `dy`, so don't define them again yourself.

---

## 📚 Add-on reference

All indices are **0-indexed**, and ranges `[l, r]` **include both ends**. Each file's header comment has the full details.

### ➗ `math_template.cpp`: modular arithmetic and number theory

**Setup:** `precomputeInvFact()` for nCr / nPr, `sieve()` for the sieve and fast factorization.

| Function | What it does |
|---|---|
| `addMod`, `subMod`, `mulMod(a, b, MOD)` | `+ − ×` under a modulo (`mulMod` never overflows) |
| `binPow(a, b, MOD)` | aᵇ mod M in O(log b) |
| `modInv(a, MOD)`, `divMod(a, b, MOD)` | inverse and division (prime MOD) |
| `modInvAny(a, m)` | inverse for **any** m (−1 if it doesn't exist) |
| `ncr(n, r)`, `npr(n, r)` | combinations and permutations mod MOD |
| `spf[x]`, `primes`, `isPrimeSmall(x)` | sieve up to `maxN` |
| `factorize(x)` | `360 → {{2,3}, {3,2}, {5,1}}` |
| `divisors(x)` | `12 → {1, 2, 3, 4, 6, 12}` |
| `countDivisors`, `sumDivisors`, `phi` | from the factorization |
| `extGcd(a, b, x, y)`, `lcmSafe(a, b)` | extended GCD, overflow-safe LCM |
| `isPrime(x)` | Miller-Rabin, always correct up to 10¹⁸ |
| `factorBig(x)` | Pollard's rho, factors numbers up to 10¹⁸ |

```cpp
out(ncr(5, 2));             // 10
out(binPow(2, 10, MOD));    // 1024
```

### 🔤 `string_hashing.cpp`: compare substrings in O(1)

| Function | What it does |
|---|---|
| `Hashing hs(str)` | O(n) preprocessing |
| `hs.get(l, r)` | hash of `str[l..r]` as a pair |
| `hs.key(l, r)` | the same hash as a single `ll` (works with `set`, `usl`, `uml`) |
| `hs.full()` | hash of the whole string |
| `uspl`, `umpl`, `usvl`, `umvl` | hack-safe hash sets and maps for pairs and vectors |

```cpp
Hashing hs("abacaba");
if (hs.get(0, 2) == hs.get(4, 6)) yes;   // "aba" == "aba"
```

Works with any characters, uses a random base (safe against anti-hash tests), and can compare substrings of different strings.

### 🌲 `segment_tree.cpp`: lazy segment tree

| Function | What it does |
|---|---|
| `segTree st(a)` / `segTree st(n)` | build from an array, or n zeros |
| `st.update(l, r, x)` | range update |
| `st.query(l, r)` | range answer |
| `st.set(i, x)`, `st.get(i)` | single element |

The default is **range add + range sum**. The header has copy-paste recipes for **add/assign × sum/min/max**: you only edit 4 lines in the `CHANGE THESE` block.

### 🌳 `trie.cpp`: string trie and XOR trie

| String `Trie` | XOR `XorTrie` |
|---|---|
| `insert`, `erase`, `count`, `contains` | `insert`, `erase`, `count` |
| `countPrefix(p)`: words starting with p | `maxXor(x)`, `minXor(x)` |
| `kth(k)`: k-th word in sorted order | `countXorLess(x, k)` |
| `wordsWithPrefix(p, limit)`: autocomplete | `kth(k)`: k-th smallest number |
| `longestStoredPrefix(w)`, `lcpWith(w)` | `BITS = 60` for values up to 10¹⁸ |

```cpp
// Max XOR subarray
XorTrie xt; xt.insert(0);
ll pre = 0, best = 0;
for (ll x : a) { pre ^= x; best = max(best, xt.maxXor(pre)); xt.insert(pre); }
```

### 🔗 `dsu.cpp`: Disjoint Set Union

| Function | What it does |
|---|---|
| `DSU d(n)` | n separate groups |
| `d.unite(a, b)` | merge; returns `false` if already together (useful for cycle detection) |
| `d.same(a, b)`, `d.find(a)`, `d.size(a)` | queries |
| `d.components`, `d.groups()` | number of groups, and the list of groups |
| `RollbackDSU` | `snapshot()` / `rollback(snap)` to undo unions |

### 📊 `fenwick.cpp`: Fenwick tree (BIT)

| Function | What it does |
|---|---|
| `BIT b(n)` / `BIT b(a)` | build in O(n) |
| `b.add(i, x)`, `b.set(i, x)`, `b.get(i)` | single element |
| `b.sum(r)`, `b.sum(l, r)` | prefix sum and range sum |
| `b.lowerBound(k)` | first index where the prefix sum reaches k (k-th element when storing counts) |
| `RangeBIT rb(a)` | `rb.add(l, r, x)` and `rb.sum(l, r)` |

### 🗺 `graph.cpp`: graph basics

| Function | Use it when |
|---|---|
| `bfs(adj, src)`, `multiBfs(adj, sources)` | all edges cost the same |
| `zeroOneBfs(adj, src)` | edge weights are only 0 or 1 |
| `dijkstra(adj, src, par)`, `getPath(par, v)` | non-negative weights, and printing the path |
| `components(adj)` | connected components (no recursion, safe for deep graphs) |
| `topoSort(adj)`, `hasCycleDirected(adj)` | "do A before B" problems; returns empty if there's a cycle |
| `gridBfs(grid, sources)` | grids of characters with `'#'` walls |

```cpp
vector<vpl> adj(n);      // {neighbour, weight}
vl par;
vl dist = dijkstra(adj, 0, par);
if (dist[n - 1] == INF) out(-1);
```

### 🧬 `lca.cpp`: lowest common ancestor (binary lifting)

| Function | What it does |
|---|---|
| `LCA t(adj, root)` | works with weighted (`vector<vpl>`) or unweighted (`vector<vl>`) trees |
| `t.lca(u, v)` | lowest common ancestor |
| `t.kthAncestor(v, k)`, `t.kthOnPath(u, v, k)` | jumping up, walking along a path |
| `t.dist(u, v)`, `t.distW(u, v)` | edges on the path, and the sum of their weights |
| `t.pathMax(u, v)`, `t.pathMin(u, v)` | max and min edge weight on the path |
| `t.isAncestor(u, v)` | ancestor check |

### ⚡ `sparse_table.cpp`: O(1) range queries on a fixed array

```cpp
SparseTable<MinOp> mn(a);   mn.query(l, r);
SparseTable<MaxOp> mx(a);   mx.query(l, r);
SparseTable<GcdOp> g(a);    g.query(l, r);
// also AndOp, OrOp
```

Only for arrays that **don't change**. It doesn't work for sum or xor: use prefix sums or `fenwick.cpp` for those.

---

## 🔍 Stress testing: finding why you get WA

Your code passes the samples but gets **Wrong Answer**? Compare it with a slow but obviously correct brute force on thousands of tiny random inputs. The script stops at the first input where they disagree.

**1. Put these 4 files in one folder:**

| File | What it is |
|---|---|
| `sol.cpp` | your solution |
| `brute.cpp` | a slow, simple solution you're sure is correct |
| `gen.cpp` | from `tools/`; prints one random test |
| `stress.sh` or `stress.bat` | from `tools/`; runs everything |

**2. Edit `main()` in `gen.cpp`** so it prints input in your problem's format:

```cpp
cout << 1 << '\n';              // number of test cases
ll n = rnd(1, 8);               // keep tests SMALL
cout << n << '\n';
print(randArray(n, 1, 10));
```

Helpers: `rnd(l, r)`, `randArray`, `randPerm`, `randString`, `randTree`, `randGraph`, `randConnectedGraph`, `printEdges` (with optional random weights).

**3. Run it**

```bash
# Linux / macOS / Git Bash
chmod +x stress.sh
./stress.sh            # 1000 tests
./stress.sh 5000       # 5000 tests
```

```bat
:: Windows (Command Prompt or PowerShell)
stress.bat
stress.bat 5000
```

**4. Read the result**

```
WRONG ANSWER on test 1
----- input -----
1
2
2 5
----- sol -----
2
----- brute -----
5
```

Now you have a tiny input that breaks your code. It's also saved in `input.txt`, and `./gen 1` regenerates the same test every time.

---

## 🏆 Tips for contests

- **Prepare before the contest:** have your usual add-ons ready to paste, so you're not scrolling through files during the contest.
- **Before submitting, check:**
  - Did you comment out `cin >> tc;` for single-test problems?
  - Is `maxN` big enough for this problem's constraints?
  - Is `ll` used for sums and products?
- **On WA, stress test.** It finds most bugs in a few minutes.
- **Interactive problems:** flush after every query with `cout << flush;` or use `endl`, because `fastIo()` buffers output.

---

## ❓ FAQ

<details>
<summary><b>"bits/stdc++.h: No such file or directory"</b></summary>

You're not using GCC. On Windows, install MSYS2 (see <a href="#-requirements">Requirements</a>). On macOS, use <code>g++-14</code> from Homebrew instead of the default <code>g++</code>.
</details>

<details>
<summary><b>Why paste instead of <code>#include "addons/dsu.cpp"</code>?</b></summary>

Online judges only accept a single file, so an <code>#include</code> of your own file fails there. Pasting keeps your submission self-contained.
</details>

<details>
<summary><b>My program uses too much memory</b></summary>

<code>math_template.cpp</code> allocates arrays of size <code>maxN</code>, and <code>trie.cpp</code> uses about 108 bytes per node. Lower <code>maxN</code> to match the problem, and only paste the add-ons you actually need.
</details>

<details>
<summary><b>Can I use this in contests?</b></summary>

Yes. Using your own pre-written code is allowed on Codeforces, CodeChef, AtCoder and in ICPC (as part of your printed team notebook). Always check the specific contest's rules.
</details>

<details>
<summary><b>I'm getting strange errors mentioning <code>first</code> or <code>second</code></b></summary>

That's the <code>f</code> / <code>s</code> macros renaming a variable you called <code>f</code> or <code>s</code>. Rename your variable, or delete the two <code>#define</code> lines.
</details>

---

## 🤝 Contributing

Found a bug or want a new add-on? Open an **issue** or a **pull request**. Please keep the same style:

- a header comment covering **what it is**, **where to put it** and **how to use it**
- 0-indexed, with ranges that include both ends
- tested against a brute force

If this helped you, a ⭐ on the repo would be appreciated!

---

## 📄 License

[MIT](LICENSE): free to use, copy and change, in contests or anywhere else.