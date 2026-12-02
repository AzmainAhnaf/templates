// Problem Name: Unusual Matrix
// Problem Link: https://codeforces.com/contest/1475/problem/F

#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>

using namespace std;
using namespace __gnu_pbds;

// #pragma GCC optimize("O3")
// #pragma GCC target("sse4")
// #pragma GCC optimize("unroll-loops")
// #pragma GCC target("avx2,bmi2,lzcnt")

#define vi vector<int>
#define PB push_back
#define MP make_pair
#define vll vector<long long>
#define ll long long
#define all(x) x.begin(), x.end()
#define F first
#define S second
#define ld long double
#define vld vector<long double>
#define pll pair<ll, ll>
#define pii pair<int, int>
#define pld pair<ld, ld>
#define vpii vector<pair<int, int>>
#define GCD __gcd
#define INT __int128

#define ordered_set tree<ll, null_type,less_equal<ll>, rb_tree_tag,tree_order_statistics_node_update>


const ll mod = 998244353;
const ll MOD = 1e9 + 7;
const ll PHI = MOD - 1;
const ll INF = 1e18;
const int inf = 1e9;
const ld eps = 1e-6;
const ll inv2 = (mod + 1) / 2ll;
const ld pi = acos(-1);

struct TwoSatSolver {

    int n;
    vector<vi> adj, adj_t;
    vi order, vis, id, ans;

    TwoSatSolver(int _n) {
        n = _n;
        adj.assign(2 * n + 1, vi());
        adj_t.assign(2 * n + 1, vi());
        vis.assign(2 * n + 1, false);
        id.assign(2 * n + 1, 0);
        ans.assign(n + 1, 0);
    }

    void dfs1(int node) {
        vis[node] = true;
        for (int next: adj[node]) {
            if (!vis[next]) dfs1(next);
        }
        order.PB(node);
    }

    void dfs2(int node, int code) {
        id[node] = code;
        for (int next: adj_t[node]) {
            if (!id[next]) dfs2(next, code);
        }
    }

    int NOT(int x) {
        return x + (n * (x <= n)) - (n * (x > n));
    }

    void addOR(int a, int b) {
        adj[NOT(a)].PB(b);
        adj[NOT(b)].PB(a);
        adj_t[a].PB(NOT(b));
        adj_t[b].PB(NOT(a));
    }

    void addXOR(int a, int b) {
        addOR(a, b);
        addOR(NOT(a), NOT(b));
    }

    void addXNOR(int a, int b) {
        addOR(a, NOT(b));
        addOR(b, NOT(a));
    }

    vi solve() {
        for (int i = 1; i <= 2 * n; i++) {
            if (!vis[i]) dfs1(i);
        }
        reverse(all(order));
        int T = 0;
        for (auto i: order){
            if (!id[i]) dfs2(i, ++T);
        }
        for (int i = 1; i <= n; i++) {
            if (id[i] == id[i + n]) ans[0] = -1;
            ans[i] = (id[i] > id[i + n]);
        }
        return ans;
    }

};

void f(string &a, string &b) {
    int n = (int)a.size();
    for (int i = 0; i < n; i++) {
        a[i] = '0' + (a[i] != b[i]);
    }
}

void solve(int tst){

    int n;
    cin >> n;

    TwoSatSolver ts(2 * n);

    vector<string> a(n);
    string s;
    for (int i = 0; i < n; i++) cin >> a[i];
    for (int i = 0; i < n; i++) {
        cin >> s;
        f(a[i], s);
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (a[i][j] == '1') {
                ts.addXOR(i + 1, j + 1 + n);
            }
            else {
                ts.addXNOR(i + 1, j + 1 + n);
            }
        }
    }

    vi ans = ts.solve();
    if (ans[0] == -1) cout << "NO\n";
    else cout << "YES\n";

}

signed main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    // pre();
    int tc = 1;
    cin >> tc;
    for (int i = 1; i <= tc; i++) solve(i);
    return 0;
}
