/**
 *  STRESS TESTING: snippet + comments + usage examples
 *  Print version (same code, no examples): template/icpc/stress.cpp
 *
 *  WORKFLOW
 *   1. Write void solve(): read ONE test case from cin, print to cout.
 *   2. Below it: the template, then your gen() and brute().
 *   3. Put the #ifdef STRESS block in main(), before reading t but after
 *      any cout << setprecision(...).
 *   4. g++ -std=c++17 -O2 -g -DSTRESS a.cpp -D_GLIBCXX_DEBUG \
 *          -fsanitize=address,undefined && ./a.out
 *   5. The failing test is printed and saved in in.txt (with a leading "1",
 *      so a normal build can read it: ./a.out < in.txt).
 *   6. Submit the same file. Without -DSTRESS, main() behaves normally.
 *
 *  WHAT IT CATCHES
 *   - WA            solve and brute differ (whitespace is ignored)
 *   - RE            the sanitizer stops the program; test is in in.txt
 *   - infinite loop the "ok" counter freezes; Ctrl-C; test is in in.txt
 *   - stale globals all tests run in one process, like a real multitest
 *   - BAD READ      solve/brute returned before reading the whole test
 *                   (breaks every later test), or read past its end
 *   - TLE / stack   build with -DSTRESS=0: prints one max test (tc = 0):
 *                   ./a.out > big.txt; then time a normal build on it
 *
 *  WRITING gen()
 *   - Print one test, without the "t" line. tc = 1, 2, 3... is the test
 *     number and also the seed, so a failing test repeats on every run.
 *   - Grow n slowly with tc: the first failure is then usually tiny.
 *   - Randomise the value bound as well: rnd(1, c) with small c gives ties
 *     and duplicates, which is where most bugs are.
 *   - tc == 0 means: print the max test.
 *
 *  RECIPES
 *   permutation          pr(perm(n));
 *   distinct, sorted     pr(distinct(n, 1, 20));   shuffle it if order matters
 *   MEX-style array      pr(arr(n, 0, rnd(0, n)));
 *   segment              int l = rnd(1, n), r = rnd(l, n);
 *   string               string s(n, 'a'); for (auto &c : s) c = "ab"[rnd(0, 1)];
 *   tree / weighted      pr(gtree(n));   pr(gtree(n), 9);
 *   parent array         for (int i = 2; i <= n; i++) cout << rnd(1, i-1) << ' ';
 *   connected graph      auto e = ggraph(n, m); cout << n << ' ' << e.size();
 *                        (print e.size(): m is raised to n-1 if too small and
 *                        lowered if the graph would be over-full)
 *   DAG / directed       ggraph(n, m, 2)   ggraph(n, m, 3)
 *   bipartite L x R      for u in L, for v in R: if (rnd(0, 1)) add {u, v}
 *
 *  PITFALLS
 *   - debug() must print to cerr; on cout it becomes part of the answer.
 *   - scanf/printf/getchar bypass the redirect: use the bash loop at the
 *     end of the template.
 *   - solve/brute must be void. With the personal template (solve returns a
 *     value) they do not compile here, on purpose. Wrap them:
 *         run([] { cout << solve() << '\n'; }, in)     // same for brute
 *
 *  RUN AN EXAMPLE:  g++ -std=c++17 -O2 -DSTRESS -DEX=2 stress_examples.cpp
 *   EX=1  formula vs simulation      Chennai H, Push Apart
 *         add -DBUG to see a failure being caught
 *   EX=2  tree, answer mod p         Chennai B, Candlelight
 *   EX=3  weighted directed graph    Dijkstra vs Bellman-Ford
 *   EX=4  any valid answer accepted  Kanpur J, RPS Game      (own check)
 *   EX=5  floating point answer      Chennai E, Not Coprime  (own check)
**/
#include <bits/stdc++.h>
using namespace std;

#define int long long
using pii = pair<int, int>;
using vi = vector<int>; using vvi = vector<vi>;
using vii = vector<pii>; using vvii = vector<vii>;
mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());

#ifndef EX
#define EX 1
#endif

// ====================== TEMPLATE, PART 1 ======================
// [CORE]
int tc = 0; // test number, 0 = print the max test
long long rnd(long long l, long long r) {
    if (l > r) abort(); // bad range in gen
    return l + rng() % (r - l + 1);
}
vi arr(int n, long long l, long long r) {
    vi a(n); for (auto &x : a) x = rnd(l, r);
    return a;
}
void pr(vi a) {
    for (auto x : a) cout << x << ' ';
    cout << '\n';
}

// [OPT] random permutation of 1..n
vi perm(int n) {
    vi p(n); iota(p.begin(), p.end(), 1);
    shuffle(p.begin(), p.end(), rng);
    return p;
}
// [OPT] n distinct values, sorted
vi distinct(int n, long long l, long long r) {
    if (r - l + 1 < n) abort();
    set<int> s;
    while ((int)s.size() < n) s.insert(rnd(l, r));
    return vi(s.begin(), s.end());
}
// [OPT] print edges; w > 0 adds random weights 1..w
void pr(vii e, int w = 0) {
    for (auto [u, v] : e) {
        cout << u << ' ' << v;
        if (w) cout << ' ' << rnd(1, w);
        cout << '\n';
    }
}
// [OPT] tree, needs perm. k = position in the list j below:
// random, path, star, binary, broom, deep
vii gtree(int n, int k = -1) {
    if (k < 0) k = rnd(0, 5);
    vi p = perm(n); vii e;
    for (int i = 1; i < n; i++) {
        long long j[] = {rnd(0, i - 1), i - 1, 0,
            (i - 1) / 2, min(i - 1, n / 2),
            i - rnd(1, min<int>(i, 3))};
        int u = p[i], v = p[j[k]];
        if (rnd(0, 1)) swap(u, v);
        e.push_back({u, v});
    }
    shuffle(e.begin(), e.end(), rng);
    return e;
}
// [OPT] simple graph, needs perm and gtree:
// 0 connected, 1 any, 2 DAG, 3 directed
vii ggraph(int n, int m, int k = 0) {
    long long mx = 1LL * n * (n - 1) / (k == 3 ? 1 : 2);
    m = min<long long>(m, mx);
    vi p = perm(n); vii e; set<pii> s;
    auto add = [&](int u, int v) {
        if (k != 3 && u > v) swap(u, v);
        if (u == v || !s.insert({u, v}).second) return;
        if (k < 2 && rnd(0, 1)) swap(u, v);
        e.push_back({p[u - 1], p[v - 1]});
    };
    if (k == 0) for (auto [u, v] : gtree(n)) add(u, v);
    while ((int)e.size() < m) add(rnd(1, n), rnd(1, n));
    shuffle(e.begin(), e.end(), rng);
    return e;
}

// ========================== EXAMPLES ==========================
#if EX <= 3 // the default check; EX 4 and 5 write their own
bool check(string in, string out, string exp) {
    istringstream A(out), B(exp);
    istream_iterator<string> a(A), b(B), end;
    return equal(a, end, b, end);
}
#endif

#if EX == 1
// Chennai H. Guess: picking an element strictly between min and max adds 2
// to the answer; if there is none, any pick adds 1; all equal stays 0.
void solve() {
    int n, k; cin >> n >> k;
    vi a(n); for (auto &x : a) cin >> x;
    int mn = *min_element(a.begin(), a.end());
    int mx = *max_element(a.begin(), a.end());
    if (mn == mx) { cout << 0 << '\n'; return; }
    bool mid = false;
    for (int x : a) mid |= mn < x && x < mx;
#ifdef BUG
    mid = true; // forgets the case of only two distinct values
#endif
    cout << mx - mn + k * (mid ? 2 : 1) << '\n';
}
int go(vi a, int k) { // try every sequence of picks
    if (!k) return *max_element(a.begin(), a.end())
                 - *min_element(a.begin(), a.end());
    int best = 0;
    for (int p : a) {
        vi b = a;
        for (auto &x : b) x += (x > p) - (x < p);
        best = max(best, go(b, k - 1));
    }
    return best;
}
void brute() {
    int n, k; cin >> n >> k;
    vi a(n); for (auto &x : a) cin >> x;
    cout << go(a, k) << '\n';
}
void gen() {
    int n = tc ? rnd(2, min<int>(5, 2 + tc / 200)) : 200000;
    int k = tc ? rnd(1, 4) : 1000000000;
    int c = tc ? rnd(1, 6) : 1000000000; // small c: many ties
    cout << n << ' ' << k << '\n'; pr(arr(n, 1, c));
}

#elif EX == 2
// Chennai B. A set of k vertices is the alive set for an expected time of
// k!(n-k)!/(n+1)!, so count connected sets by size with a tree knapsack.
const int MOD = 998244353;
int pw(int b, int e) {
    int r = 1;
    for (b %= MOD; e; e /= 2, b = b * b % MOD) if (e & 1) r = r * b % MOD;
    return r;
}
int weight(int n, int k) { // k!(n-k)!/(n+1)!
    static vi f = {1};
    while ((int)f.size() <= n + 1) f.push_back(f.back() * f.size() % MOD);
    return f[k] * f[n - k] % MOD * pw(f[n + 1], MOD - 2) % MOD;
}
void solve() {
    int n; cin >> n;
    vvi g(n + 1);
    for (int i = 1; i < n; i++) {
        int u, v; cin >> u >> v;
        g[u].push_back(v); g[v].push_back(u);
    }
    vi cnt(n + 1);
    auto dfs = [&](auto &self, int u, int p) -> vi {
        vi f = {0, 1}; // f[k] = connected sets of size k with top vertex u
        for (int v : g[u]) if (v != p) {
            vi h = self(self, v, u), r(f.size() + h.size() - 1);
            h[0] = 1;
            for (int i = 1; i < (int)f.size(); i++)
                for (int j = 0; j < (int)h.size(); j++)
                    r[i + j] = (r[i + j] + f[i] * h[j]) % MOD;
            f = r;
        }
        for (int k = 1; k < (int)f.size(); k++) cnt[k] = (cnt[k] + f[k]) % MOD;
        return f;
    };
    dfs(dfs, 1, 0);
    int ans = 0;
    for (int k = 1; k <= n; k++) ans = (ans + cnt[k] * weight(n, k)) % MOD;
    cout << ans << '\n';
}
void brute() { // every subset; in a forest, connected <=> V - E = 1
    int n; cin >> n;
    vii e(n - 1); for (auto &[u, v] : e) cin >> u >> v;
    int ans = 0;
    for (int m = 1; m < (1 << n); m++) {
        int k = __builtin_popcountll(m), c = k;
        for (auto [u, v] : e) c -= (m >> (u - 1) & 1) && (m >> (v - 1) & 1);
        if (c == 1) ans = (ans + weight(n, k)) % MOD;
    }
    cout << ans << '\n';
}
void gen() {
    int n = tc ? rnd(2, min<int>(9, 2 + tc / 100)) : 5000;
    cout << n << '\n';
    pr(tc ? gtree(n) : gtree(n, 1)); // max test: a path, deepest recursion
}

#elif EX == 3
// Shortest distances from vertex 1, -1 if unreachable.
void solve() {
    int n, m; cin >> n >> m;
    vvii g(n + 1);
    while (m--) { int u, v, w; cin >> u >> v >> w; g[u].push_back({v, w}); }
    vi d(n + 1, -1);
    priority_queue<pii, vii, greater<pii>> q; q.push({0, 1});
    while (!q.empty()) {
        auto [x, u] = q.top(); q.pop();
        if (d[u] != -1) continue;
        d[u] = x;
        for (auto [v, w] : g[u]) if (d[v] == -1) q.push({x + w, v});
    }
    for (int i = 1; i <= n; i++) cout << d[i] << " \n"[i == n];
}
void brute() {
    int n, m; cin >> n >> m;
    vector<array<int, 3>> e(m); for (auto &[u, v, w] : e) cin >> u >> v >> w;
    const int INF = 1e18;
    vi d(n + 1, INF); d[1] = 0;
    for (int i = 0; i < n; i++)
        for (auto [u, v, w] : e) if (d[u] < INF) d[v] = min(d[v], d[u] + w);
    for (int i = 1; i <= n; i++) cout << (d[i] < INF ? d[i] : -1) << " \n"[i == n];
}
void gen() {
    int n = tc ? rnd(1, min<int>(8, 2 + tc / 200)) : 200000;
    int m = tc ? rnd(0, 2 * n) : 200000;
    auto e = ggraph(n, m, 3);
    cout << n << ' ' << e.size() << '\n'; // e.size(), not m
    pr(e, tc ? 9 : 1000000000);
}

#elif EX == 4
// Kanpur J. Any optimal order is accepted: brute() prints only the optimal
// value, and check() validates the string.
void solve() {
    int c[3]; for (int &x : c) cin >> x; // R, P, S: each beats the previous
    int mn = min({c[0], c[1], c[2]}), m = 0;
    while (c[m] != mn || (c[(m + 1) % 3] == mn && m < 2)) m++;
    if (c[(m + 1) % 3] == mn) m = 0; // then m = 0 and m = 2 are the minima
    int A = (m + 1) % 3, B = (m + 2) % 3, x = c[A] - mn, y = c[B] - mn;
    string s, L = "RPS";
    for (int i = 0; i < mn; i++) { s += L[A]; s += L[B]; s += L[m]; }
    for (int i = 0; i < max(x, y); i++) {
        if (i < x) s += L[A];
        if (i < y) s += L[B];
    }
    cout << (int)s.size() - max<int>(1, max(x, y)) << '\n' << s << '\n';
}
int good(const string &s) {
    int g = 0; string L = "RPS";
    for (int i = 1; i < (int)s.size(); i++)
        g += (L.find(s[i - 1]) + 1) % 3 == L.find(s[i]);
    return g;
}
void brute() {
    int r, p, q; cin >> r >> p >> q;
    string s = string(p, 'P') + string(r, 'R') + string(q, 'S');
    int best = 0;
    do best = max(best, good(s)); while (next_permutation(s.begin(), s.end()));
    cout << best << '\n';
}
bool check(string in, string out, string exp) {
    istringstream I(in), A(out), B(exp);
    int r, p, q, best, m; string s, extra;
    I >> r >> p >> q; B >> best;
    if (!(A >> m >> s) || A >> extra) return false; // wrong format
    return m == best && good(s) == m && (int)s.size() == r + p + q
        && count(s.begin(), s.end(), 'R') == r
        && count(s.begin(), s.end(), 'P') == p;
}
void gen() {
    int M = tc ? min<int>(3, 1 + tc / 100) : 66666;
    int r, p, s;
    do r = rnd(0, M), p = rnd(0, M), s = rnd(0, M); while (r + p + s < 2);
    cout << r << ' ' << p << ' ' << s << '\n';
}

#elif EX == 5
// Chennai E. Each a_i <= 2500 has at most one prime factor > 50, so try all
// subsets of the 15 small primes; what they miss forces its big prime.
void solve() {
    int n; cin >> n;
    vi P = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41, 43, 47};
    vii a(n); // {mask of small primes, big prime or 1}
    for (auto &[mask, big] : a) {
        cin >> big;
        for (int i = 0; i < 15; i++)
            while (big % P[i] == 0) big /= P[i], mask |= 1 << i;
    }
    vi seen(2501, -1);
    double best = 1e308;
    for (int s = 0; s < (1 << 15); s++) {
        double x = 1;
        for (int i = 0; i < 15; i++) if (s >> i & 1) x *= P[i];
        for (auto [mask, big] : a) if (!(mask & s)) {
            if (big == 1) { x = INFINITY; break; }
            if (seen[big] != s) seen[big] = s, x *= big;
        }
        best = min(best, x);
    }
    cout << best << '\n'; // setprecision is in main()
}
void brute() {
    int n; cin >> n;
    vi a(n); for (auto &x : a) cin >> x;
    for (int x = 2;; x++) {
        bool ok = true;
        for (int y : a) ok &= __gcd(x, y) != 1;
        if (ok) { cout << x << '\n'; return; }
    }
}
bool check(string, string out, string exp) {
    double a, b;
    if (!(istringstream(out) >> a) || !(istringstream(exp) >> b)) return false;
    return abs(a - b) <= 1e-6 * max(1.0, abs(b)); // also false for NaN
}
void gen() {
    int n = tc ? rnd(2, 4) : 90;
    cout << n << '\n';
    for (int i = 0; i < n; i++) { // mix in primes > 50 on purpose
        if (!tc) cout << rnd(2, 2500) << ' ';
        else if (rnd(0, 3)) cout << rnd(2, 20) << ' ';
        else cout << (rnd(0, 1) ? 53 : 59) * rnd(1, 3) << ' ';
    }
    cout << '\n';
}
#endif

// ====================== TEMPLATE, PART 2 ======================
// [CORE] never changes
string run(void (*f)(), string in) {
    istringstream i(in); ostringstream o; string s;
    cin.rdbuf(i.rdbuf()); auto old = cout.rdbuf(o.rdbuf());
    f();
    cout.rdbuf(old);
    if (cin && !(cin >> s)) return o.str();
    cerr << "BAD READ (too much / too little), see in.txt\n";
    exit(1);
}
void stress() {
    for (tc = 1;; tc++) {
        rng.seed(tc); // test tc is the same in every run
        string in = run(gen, "");
        ofstream("in.txt") << "1\n" << in; // survives RE/TLE
        string b = run(brute, in), a = run(solve, in);
        if (!check(in, a, b)) {
            cerr << "\nWA on test " << tc << "\n" << in
                 << "-- brute\n" << b << "\n-- solve\n" << a;
            return;
        }
        if (tc % 1000 == 0) cerr << tc << " ok\r";
    }
}
// Python brute or scanf/printf? Separate programs + bash
// gen's main(c, v): tc = atoi(v[1]); rng.seed(tc); gen();
// for ((i=1;;i++)); do ./gen $i >in
//   timeout 5 ./a <in >o1 || break; ./b <in >o2
//   diff -wB o1 o2 || break; done; cat in

// ============================ MAIN ============================
int32_t main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout << setprecision(12);
#ifdef STRESS
    if (STRESS) stress(); else cout << "1\n", gen();
    return 0;
#endif
    int t; cin >> t;
    while (t--) solve();
    return 0;
}

/* What a failure looks like (EX=1 with -DBUG), stderr:

WA on test 2
2 2
2 1 
-- brute
3

-- solve
5
*/
