// Demo (tree): choose as many vertices as possible, no two adjacent.
// solve() uses a tempting greedy that is WRONG; the stress test disproves it.
// Wrong:  g++ -std=c++17 demo_tree.cpp -o demo_tree && ./demo_tree
// Fixed:  add -DFIXED (runs until Ctrl-C)
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define STRESS 1 // normally passed as -DSTRESS; delete to run normally
using pii = pair<int, int>; using vii = vector<pii>;
using vi = vector<int>; using vvi = vector<vi>;
mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());

void solve() {
    int n; cin >> n;
    vvi g(n + 1);
    for (int i = 1; i < n; i++) {
        int u, v; cin >> u >> v;
        g[u].push_back(v); g[v].push_back(u);
    }
#ifndef FIXED
    // BUG: "take all even depths or all odd depths, whichever is more"
    int cnt[2] = {0, 0};
    auto dfs = [&](auto &self, int u, int p, int d) -> void {
        cnt[d % 2]++;
        for (int v : g[u]) if (v != p) self(self, v, u, d + 1);
    };
    dfs(dfs, 1, 0, 0);
    cout << max(cnt[0], cnt[1]) << '\n';
#else
    // {best without u, best with u} in the subtree of u
    auto dfs = [&](auto &self, int u, int p) -> pii {
        int no = 0, yes = 1;
        for (int v : g[u]) if (v != p) {
            auto [a, b] = self(self, v, u);
            no += max(a, b); yes += a;
        }
        return {no, yes};
    };
    auto [a, b] = dfs(dfs, 1, 0);
    cout << max(a, b) << '\n';
#endif
}

// ---------------- template: helpers ----------------
int tc = 0; // test number, 0 = print the max test
long long rnd(long long l, long long r) {
    if (l > r) abort(); // bad range in gen
    return l + rng() % (r - l + 1);
}
vi perm(int n) {
    vi p(n); iota(p.begin(), p.end(), 1);
    shuffle(p.begin(), p.end(), rng);
    return p;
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

// ------------- written for this problem -------------
void gen() {
    int n = tc ? rnd(1, min<int>(8, 2 + tc / 200)) : 200000;
    cout << n << '\n'; pr(gtree(n));
}
void brute() { // try every subset of vertices
    int n; cin >> n;
    vii e(n - 1); for (auto &[u, v] : e) cin >> u >> v;
    int best = 0;
    for (int m = 0; m < (1 << n); m++) {
        bool ok = true;
        for (auto [u, v] : e)
            if ((m >> (u - 1) & 1) && (m >> (v - 1) & 1)) ok = false;
        if (ok) best = max<int>(best, __builtin_popcountll(m));
    }
    cout << best << '\n';
}
bool check(string in, string out, string exp) {
    istringstream A(out), B(exp);
    istream_iterator<string> a(A), b(B), end;
    return equal(a, end, b, end);
}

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

int32_t main() {
#ifdef STRESS
    if (STRESS) stress(); else cout << "1\n", gen();
    return 0;
#endif
    int t; cin >> t;
    while (t--) solve();
}
