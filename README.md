# Competitive Programming Templates (C++)

A beginner-friendly C++ template for competitive programming, plus **paste-in add-ons** for the data structures and algorithms that come up most often.
Every file explains, in its header comment, what the code does, where it goes, and how to use it. Every add-on has been tested against brute-force solutions.

Made by **Shivam Anand** ([@who-shiv4m](https://github.com/who-shiv4m)).

---

## Folder structure

```
template.cpp          Main template: start every problem from this
addons/               Paste-in blocks (copy into template.cpp when needed)
  math_template.cpp
  string_hashing.cpp
  segment_tree.cpp
  trie.cpp
  dsu.cpp
  fenwick.cpp
  graph.cpp
  lca.cpp
  sparse_table.cpp
tools/                Debugging tools (separate programs, NOT pasted in)
  gen.cpp
  stress.sh
  stress.bat
```

---

## Quick start

1. Copy `template.cpp` and write your solution inside `letsGo()` (it solves **one** test case).
2. If the problem has only one test case, comment out the `cin >> tc;` line in `main()`.
3. Compile:

```bash
g++ -std=c++17 -O2 template.cpp -o sol              # normal
g++ -std=c++17 -O2 -Dlocalenv template.cpp -o sol   # turns on dbg(x) output
```

> **GCC only.** `<bits/stdc++.h>` and `ordered_set` (pbds) need GCC, which is what Codeforces, CodeChef and AtCoder use. On Windows install MinGW/MSYS2. On macOS install GCC (`brew install gcc`), because the default `g++` there is Clang.

---

## Using an add-on

Online judges accept **one file**, so add-ons are **copy-pasted**, not `#include`d.

1. Open the add-on and copy everything in it.
2. In `template.cpp`, paste it right **after** this line:
   ```cpp
   const ll maxN = 1e6 + 5;
   ```
3. If the add-on needs setup (see the table below), call it **once** at the start of `main()`, before the test-case loop:
   ```cpp
   int32_t main()
   {
       fastIo();
       precomputeInvFact();   // math: nCr / nPr
       sieve();               // math: spf / primes / fast factorize
       ...
   ```

You can paste in as many add-ons as you like, in any order. None of them depend on each other.

---

## What's inside

### Main template

| Feature | What it gives you | Example |
|---|---|---|
| Short types | `ll`, `vl`, `pl`, `vpl`, `vvl`, `sl`, `ml`, ... | `vvl grid(n, vl(m));` |
| Loop macros | `rep` (end excluded), `rrep` (both ends included, backwards) | `rep(i, 0, n)` |
| I/O helpers | read or print a whole vector, `out`, `yes`, `no`, `nl` | `vl a(n); cin >> a;` |
| `dbg(x)` | prints `x = value` only on your machine | `dbg(a);` |
| `customHash`, `uml`, `usl` | `unordered_map` / `unordered_set` that resist anti-hash tests | `uml freq;` |
| `ordered_set` | set with k-th element and rank in O(log n) | `os.find_by_order(k)` |
| Notes section | spaces for problem, constraints, observations, edge cases | |

### Add-ons

| File | What it does | Setup | Example |
|---|---|---|---|
| `math_template.cpp` | Modular arithmetic, nCr / nPr, sieve, factorization, divisors, phi, extended GCD, Miller-Rabin, Pollard's rho | `precomputeInvFact()`, `sieve()` | `ncr(5, 2)` → `10` |
| `string_hashing.cpp` | O(1) substring comparison with double hashing and a random base; safe hashes for pairs and vectors | none | `hs.get(0, 2) == hs.get(4, 6)` |
| `segment_tree.cpp` | Lazy segment tree: range update and range query, with recipes for add/assign × sum/min/max | none | `st.update(l, r, x); st.query(l, r);` |
| `trie.cpp` | String trie (prefix count, k-th word, autocomplete) and XOR trie (max/min XOR, count XOR < k) | none | `t.countPrefix("ab")`, `xt.maxXor(x)` |
| `dsu.cpp` | Disjoint Set Union (components, sizes, cycle check), plus a rollback version | none | `d.unite(a, b); d.same(a, b);` |
| `fenwick.cpp` | Fenwick tree (point update, range sum, k-th element), plus a range-update version | none | `b.add(i, x); b.sum(l, r);` |
| `graph.cpp` | BFS, multi-source BFS, components, Dijkstra with path, 0-1 BFS, topological sort, grid BFS | none | `dijkstra(adj, 0, par)` |
| `lca.cpp` | LCA by binary lifting: k-th ancestor, distance, path sum/max/min, k-th node on a path | none | `t.lca(u, v)`, `t.dist(u, v)` |
| `sparse_table.cpp` | O(1) range min / max / gcd / and / or on a fixed array | none | `SparseTable<MinOp> mn(a); mn.query(l, r);` |

**Note:** `graph.cpp` defines `INF`, `dx` and `dy`, so don't define them again yourself.

---

## Stress testing (finding why you get WA)

When your solution fails and you can't see why, compare it with a slow but obviously correct **brute force** on thousands of small random inputs.

Put these in one folder:

| File | What it is |
|---|---|
| `sol.cpp` | your solution |
| `brute.cpp` | a simple, slow, surely-correct solution |
| `gen.cpp` | prints one random test (edit its `main()` for your problem's input format) |
| `stress.sh` / `stress.bat` | runs everything and stops at the first difference |

```bash
# Linux / macOS / Git Bash
chmod +x stress.sh
./stress.sh          # 1000 tests
./stress.sh 5000     # 5000 tests
```

```bat
:: Windows Command Prompt
stress.bat
stress.bat 5000
```

When the outputs differ, it prints the input and both outputs. The failing input is also saved in `input.txt`.

**Tips**
- Keep tests **tiny** (n ≤ 10) so you can trace a failing case by hand.
- `gen.cpp` has helpers for random arrays, permutations, strings, trees and connected graphs (with or without weights).
- The same seed always gives the same test, so `./gen 37` reproduces test 37.

---

## License

MIT. Free to use, copy and change, in contests or anywhere else.
