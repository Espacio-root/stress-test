// Demo: maximum sum of a NON-EMPTY subarray. solve() has a bug on purpose.
// Run:  g++ -std=c++17 demo.cpp -o demo && ./demo
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define STRESS 1 // normally passed as -DSTRESS; delete to run normally
using vi = vector<int>;
mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());

void solve() {
    int n; cin >> n;
    vi a(n); for (auto &x : a) cin >> x;
    int best = 0, cur = 0; // BUG: best must start at a[0]
    for (int x : a) {
        cur = max(cur + x, x);
        best = max(best, cur);
    }
    cout << best << '\n';
}

// ---------------- template: helpers ----------------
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

// ------------- written for this problem -------------
void gen() {
    int n = tc ? rnd(1, min<int>(8, 2 + tc / 200)) : 200000;
    int c = tc ? rnd(1, 9) : 1000000000;
    cout << n << '\n'; pr(arr(n, -c, c));
}
void brute() { // try every subarray
    int n; cin >> n;
    vi a(n); for (auto &x : a) cin >> x;
    int best = -1e18;
    for (int l = 0; l < n; l++)
        for (int r = l, s = 0; r < n; r++) best = max(best, s += a[r]);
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
