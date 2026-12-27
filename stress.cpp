// Put below void solve(), which reads one test and prints.
// Needs bits/stdc++.h, vi, pii, vii, rng
// Type [CORE] once, reuse all contest; [OPT] only if needed.
// Find WA/RE:  g++ -std=c++17 -O2 -g -DSTRESS a.cpp
//   -D_GLIBCXX_DEBUG -fsanitize=address,undefined && ./a.out
// Max test:    g++ -O2 -DSTRESS=0 a.cpp && ./a.out > big.txt
// In main(), after setprecision, before reading t:
//   #ifdef STRESS
//     if (STRESS) stress(); else cout << "1\n", gen();
//     return 0;
//   #endif
// Submit as is: without -DSTRESS it does nothing.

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

// [CORE] write gen and brute for each problem
void gen() { // one test, WITHOUT the "t" line
    int n = tc ? rnd(1, min<int>(8, 2 + tc / 200)) : 200000;
    cout << n << '\n'; pr(arr(n, 1, tc ? rnd(1, 9) : 1e9));
}
void brute() { } // none? cin.ignore(1e9) + edit check
// [OPT] in your own check: if (i == j) return bad("i == j");
bool bad(string why) {
    cerr << "\nchecker: " << why; return false;
}
// ignores whitespace; many valid answers / doubles? edit it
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
// Python brute or scanf/printf? Separate programs + bash
// gen's main(c, v): tc = atoi(v[1]); rng.seed(tc); gen();
// for ((i=1;;i++)); do ./gen $i >in
//   timeout 5 ./a <in >o1 || break; ./b <in >o2
//   diff -wB o1 o2 || break; done; cat in
