/*
 * ============================================================
 *  Trie Add-on for the CP Template   — SHIV4M AN4ND
 *  (String Trie + Binary/XOR Trie)
 * ============================================================
 *  WHAT IT IS
 *    A trie is a tree where each edge is one character. Words that start
 *    the same way share the same path from the root, like this for
 *    "car", "cat", "dog":
 *
 *              (root)
 *              /    \
 *             c      d
 *             |      |
 *             a      o
 *            / \     |
 *           r   t    g
 *
 *    So "how many words start with 'ca'?" is answered by walking 2 steps,
 *    in O(length of the prefix), whatever the number of words.
 *
 *    1) Trie     -> for strings  (prefix counts, autocomplete, k-th word)
 *    2) XorTrie  -> for numbers, stored bit by bit (max XOR pair, etc.)
 *
 *  WHERE TO PUT IT
 *    Copy-paste this whole block into template.cpp, right AFTER:
 *        const ll maxN = 1e6 + 5;
 *    It only needs ll, vl and vector/string from the main template.
 *
 * ------------------------------------------------------------
 *  1) STRING TRIE    (all operations are O(length of the word))
 * ------------------------------------------------------------
 *    Trie t;
 *    t.insert("apple");          // Add a word (duplicates allowed)
 *    t.erase("apple");           // Remove ONE copy (does nothing if it isn't there)
 *    t.count("apple");           // How many times "apple" was inserted
 *    t.contains("apple");        // true / false
 *    t.countPrefix("app");       // How many words start with "app"
 *    t.size();                   // Total number of words
 *    t.longestStoredPrefix(w);   // Length of the longest stored word that is a prefix of w
 *    t.lcpWith(w);               // Longest prefix of w shared with ANY stored word
 *    t.kth(k);                   // k-th word in sorted (dictionary) order, 1-indexed
 *    t.wordsWithPrefix("ap", 5); // Up to 5 words starting with "ap", sorted (autocomplete)
 *
 *    Alphabet: lowercase 'a'..'z' by default. For other characters, change
 *    ALPHA and FIRST at the top of the struct:
 *        uppercase  -> ALPHA = 26, FIRST = 'A'
 *        digits     -> ALPHA = 10, FIRST = '0'
 *        any char   -> ALPHA = 128, FIRST = 0   (uses much more memory)
 *
 *    MEMORY: each node takes ALPHA * 4 bytes. A total input length of 10^6
 *    is about 108 MB with ALPHA = 26, which can hit the memory limit. If it does,
 *    reserve fewer nodes or swap the array for map<char,int>.
 *
 * ------------------------------------------------------------
 *  2) XOR TRIE    (all operations are O(BITS), about 30 steps)
 * ------------------------------------------------------------
 *    XorTrie xt;
 *    xt.insert(x);               // Add a number (duplicates allowed)
 *    xt.erase(x);                // Remove ONE copy (does nothing if it isn't there)
 *    xt.count(x);                // How many times x is stored
 *    xt.maxXor(x);               // max of (x ^ y) over all stored y
 *    xt.minXor(x);               // min of (x ^ y) over all stored y
 *    xt.countXorLess(x, k);      // How many stored y have (x ^ y) < k
 *    xt.kth(k);                  // k-th smallest stored number, 1-indexed
 *    xt.size();                  // Total numbers stored
 *    (maxXor / minXor / kth return -1 if there's no answer, e.g. the trie is empty)
 *
 *    BITS = 30 handles numbers up to ~10^9. For numbers up to 10^18, set BITS = 60.
 *    Numbers must be NON-negative.
 *
 *    Why it works: to make x ^ y as BIG as possible, at every bit
 *    (from the highest) try to go to the OPPOSITE bit of x. A 1 in a high
 *    bit beats all the lower bits combined.
 *
 *    Classic uses:
 *      - Max XOR of any two numbers: insert one by one, take maxXor before each insert
 *      - Max XOR subarray: insert prefix XORs (start with 0), take maxXor(prefix)
 *      - Count subarrays with XOR < k: same idea with countXorLess
 * ============================================================
 */

/**************************** STRING TRIE ******************************/
struct Trie
{
    static const int ALPHA = 26;     // Number of different characters
    static const char FIRST = 'a';   // The smallest character

    struct Node
    {
        int next[ALPHA];   // next[c] = child for character c, or -1 if none
        int pass = 0;      // How many words pass through this node (= words with this prefix)
        int end = 0;       // How many words END exactly here
        Node() { memset(next, -1, sizeof next); }
    };
    vector<Node> t;

    Trie() { t.emplace_back(); }   // Node 0 is the root (the empty prefix)

    int id(char c) { return c - FIRST; }

    // Walk down the trie along `word`. Returns the final node, or -1 if the path doesn't exist
    int walk(const string &word)
    {
        int cur = 0;
        for (char c : word)
        {
            cur = t[cur].next[id(c)];
            if (cur == -1) return -1;
        }
        return cur;
    }

    void insert(const string &word)
    {
        int cur = 0;
        t[cur].pass++;
        for (char c : word)
        {
            int &nxt = t[cur].next[id(c)];
            if (nxt == -1) { nxt = t.size(); t.emplace_back(); }
            cur = t[cur].next[id(c)];   // Re-read: emplace_back may have moved the vector
            t[cur].pass++;
        }
        t[cur].end++;
    }

    bool erase(const string &word)
    {
        if (count(word) == 0) return false;
        int cur = 0;
        t[cur].pass--;
        for (char c : word)
        {
            cur = t[cur].next[id(c)];
            t[cur].pass--;
        }
        t[cur].end--;
        return true;
    }

    int count(const string &word)       { int v = walk(word); return v == -1 ? 0 : t[v].end; }
    bool contains(const string &word)   { return count(word) > 0; }
    int countPrefix(const string &pre)  { int v = walk(pre); return v == -1 ? 0 : t[v].pass; }
    int size()                          { return t[0].pass; }

    // Length of the longest STORED word that is a prefix of `word` (-1 if none, 0 if "" is stored)
    int longestStoredPrefix(const string &word)
    {
        int cur = 0, best = t[0].end > 0 ? 0 : -1;
        rep(i, 0, (ll)word.size())
        {
            cur = t[cur].next[id(word[i])];
            if (cur == -1 || t[cur].pass == 0) break;
            if (t[cur].end > 0) best = i + 1;
        }
        return best;
    }

    // Length of the longest prefix of `word` that some stored word also starts with
    int lcpWith(const string &word)
    {
        int cur = 0, len = 0;
        for (char c : word)
        {
            cur = t[cur].next[id(c)];
            if (cur == -1 || t[cur].pass == 0) break;
            len++;
        }
        return len;
    }

    // k-th word in dictionary order (1-indexed, duplicates counted). "" if k is too big
    string kth(int k)
    {
        if (k < 1 || k > size()) return "";
        string res;
        int cur = 0;
        while (true)
        {
            if (k <= t[cur].end) return res;   // The word ending here comes first
            k -= t[cur].end;
            rep(c, 0, ALPHA)
            {
                int nxt = t[cur].next[c];
                if (nxt == -1) continue;
                if (k <= t[nxt].pass) { res += char(FIRST + c); cur = nxt; break; }
                k -= t[nxt].pass;
            }
        }
    }

    // Up to `limit` words that start with `pre`, in dictionary order (autocomplete)
    vector<string> wordsWithPrefix(const string &pre, int limit = INT_MAX)
    {
        vector<string> res;
        int v = walk(pre);
        if (v == -1) return res;
        string cur = pre;
        collect(v, cur, res, limit);
        return res;
    }

    void collect(int v, string &cur, vector<string> &res, int limit)
    {
        if ((int)res.size() >= limit || t[v].pass == 0) return;
        rep(i, 0, t[v].end) if ((int)res.size() < limit) res.push_back(cur);
        rep(c, 0, ALPHA)
        {
            int nxt = t[v].next[c];
            if (nxt == -1) continue;
            cur.push_back(char(FIRST + c));
            collect(nxt, cur, res, limit);
            cur.pop_back();
        }
    }
};

/**************************** XOR (BINARY) TRIE ******************************/
struct XorTrie
{
    static const int BITS = 30;   // Numbers < 2^30 (~10^9). Use 60 for numbers up to ~10^18

    vector<array<int, 2>> nxt;    // nxt[v][b] = child for bit b, or -1
    vector<int> cnt;              // cnt[v] = how many numbers pass through node v

    XorTrie() { newNode(); }      // Node 0 is the root

    int newNode()
    {
        nxt.push_back({-1, -1});
        cnt.push_back(0);
        return nxt.size() - 1;
    }

    // Child of v for bit b, only if it holds at least one number
    int go(int v, int b) { int u = nxt[v][b]; return (u != -1 && cnt[u] > 0) ? u : -1; }

    int size() { return cnt[0]; }

    void insert(ll x)
    {
        int cur = 0;
        cnt[cur]++;
        for (int i = BITS - 1; i >= 0; i--)
        {
            int b = (x >> i) & 1;
            if (nxt[cur][b] == -1) { int u = newNode(); nxt[cur][b] = u; }
            cur = nxt[cur][b];
            cnt[cur]++;
        }
    }

    int count(ll x)
    {
        int cur = 0;
        for (int i = BITS - 1; i >= 0 && cur != -1; i--) cur = go(cur, (x >> i) & 1);
        return cur == -1 ? 0 : cnt[cur];
    }

    bool erase(ll x)
    {
        if (count(x) == 0) return false;
        int cur = 0;
        cnt[cur]--;
        for (int i = BITS - 1; i >= 0; i--)
        {
            cur = nxt[cur][(x >> i) & 1];
            cnt[cur]--;
        }
        return true;
    }

    // max (x ^ y) over stored y. -1 if empty
    ll maxXor(ll x)
    {
        if (size() == 0) return -1;
        int cur = 0;
        ll res = 0;
        for (int i = BITS - 1; i >= 0; i--)
        {
            int b = (x >> i) & 1;
            if (go(cur, b ^ 1) != -1) { res |= 1LL << i; cur = go(cur, b ^ 1); }   // Opposite bit: this XOR bit becomes 1
            else cur = go(cur, b);
        }
        return res;
    }

    // min (x ^ y) over stored y. -1 if empty
    ll minXor(ll x)
    {
        if (size() == 0) return -1;
        int cur = 0;
        ll res = 0;
        for (int i = BITS - 1; i >= 0; i--)
        {
            int b = (x >> i) & 1;
            if (go(cur, b) != -1) cur = go(cur, b);                    // Same bit: this XOR bit stays 0
            else { res |= 1LL << i; cur = go(cur, b ^ 1); }
        }
        return res;
    }

    // Number of stored y with (x ^ y) < k
    ll countXorLess(ll x, ll k)
    {
        ll res = 0;
        int cur = 0;
        for (int i = BITS - 1; i >= 0 && cur != -1; i--)
        {
            int bx = (x >> i) & 1, bk = (k >> i) & 1;
            if (bk == 1)
            {
                // Going to the same bit as x makes this XOR bit 0 < 1, so that WHOLE subtree counts
                int same = go(cur, bx);
                if (same != -1) res += cnt[same];
                cur = go(cur, bx ^ 1);   // XOR bit = 1 = k's bit: still tied, keep going
            }
            else cur = go(cur, bx);      // XOR bit must be 0 to stay <= k
        }
        return res;                      // Numbers with XOR exactly == k are NOT counted
    }

    // k-th smallest stored number (1-indexed). -1 if k is out of range
    ll kth(ll k)
    {
        if (k < 1 || k > size()) return -1;
        int cur = 0;
        ll res = 0;
        for (int i = BITS - 1; i >= 0; i--)
        {
            int zero = go(cur, 0);
            ll c0 = zero == -1 ? 0 : cnt[zero];
            if (k <= c0) cur = zero;
            else { k -= c0; res |= 1LL << i; cur = go(cur, 1); }
        }
        return res;
    }
};

/*
 * EXAMPLES (put inside letsGo):
 *
 *   // String trie
 *   Trie t;
 *   for (string w : {"car", "cat", "cart", "dog"}) t.insert(w);
 *   out(t.countPrefix("ca"));                  // 3
 *   out(t.kth(2));                             // "cart"   (sorted: car, cart, cat, dog)
 *   out(t.longestStoredPrefix("cartoon"));     // 4        ("cart")
 *   for (auto &w : t.wordsWithPrefix("car")) cout << w << " ";   // car cart
 *
 *   // Max XOR subarray
 *   ll n; cin >> n; vl a(n); cin >> a;
 *   XorTrie xt; xt.insert(0);
 *   ll pre = 0, best = 0;
 *   for (ll x : a) { pre ^= x; best = max(best, xt.maxXor(pre)); xt.insert(pre); }
 *   out(best);
 */
