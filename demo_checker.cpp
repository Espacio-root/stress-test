// Demo (checker): given n, x and an array, print any two different positions
// i j with a[i] + a[j] = x, or -1 if there are none. Many answers are valid.
// Wrong:  g++ -std=c++17 demo_checker.cpp -o demo_checker && ./demo_checker
// Fixed:  add -DFIXED (runs until Ctrl-C)
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define STRESS 1 // normally passed as -DSTRESS; delete to run normally
using vi = vector<int>;
mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());

void solve() {
    int n, x; cin >> n >> x;
    vi a(n + 1); map<int, int> pos; // value -> position
    for (int i = 1; i <= n; i++) cin >> a[i], pos[a[i]] = i;
    for (int i = 1; i <= n; i++) {
        auto it = pos.find(x - a[i]);
        if (it == pos.end()) continue;
#ifdef FIXED
        if (it->second == i) continue;
#endif
        // BUG without the line above: may pair position i with itself
        cout << i << ' ' << it->second << '\n';
        return;
    }
    cout << -1 << '\n';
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
    int n = tc ? rnd(2, min<int>(8, 2 + tc / 200)) : 200000;
    int c = tc ? rnd(1, 9) : 1000000000;
    cout << n << ' ' << rnd(2, 2 * c) << '\n'; pr(arr(n, 1, c));
}
void brute() { // only has to know WHETHER an answer exists
    int n, x; cin >> n >> x;
    vi a(n); for (auto &y : a) cin >> y;
    bool found = false;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < i; j++) found |= a[i] + a[j] == x;
    cout << (found ? "YES" : "-1") << '\n';
}
bool bad(string why) { cerr << "\nchecker: " << why; return false; }

// in = the test, out = what solve() printed, exp = what brute() printed
bool check(string in, string out, string exp) {
    istringstream I(in), A(out), B(exp);
    // 1. read the test again
    int n, x; I >> n >> x;
    vi a(n + 1); for (int i = 1; i <= n; i++) I >> a[i];
    // 2. compare "is it possible?" with brute
    string e; B >> e;
    int i, j; string extra;
    if (!(A >> i)) return bad("no output");
    if (i == -1) return e == "-1" || bad("printed -1, but an answer exists");
    if (e == "-1") return bad("printed an answer, but none exists");
    // 3. validate the answer itself, exactly as the statement says
    if (!(A >> j)) return bad("second position missing");
    if (A >> extra) return bad("extra output");
    if (i < 1 || i > n || j < 1 || j > n) return bad("position out of range");
    if (i == j) return bad("same position used twice");
    if (a[i] + a[j] != x) return bad("wrong sum");
    return true;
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
