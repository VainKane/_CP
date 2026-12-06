#include <bits/stdc++.h>

using namespace std;

#define FOR(i, a, b) for (int i = (a), _b = (b); i <= _b; i++)
#define FORD(i, b, a) for (int i = (b), _a = (a); i >= _a; i--)
#define REP(i, n) for (int i = 0, _n = (n); i < _n; i++)
#define BIT(i, x) (((x) >> (i)) & 1)
#define MK(i) (1LL << (i))
#define all(v) v.begin(), v.end()
#define sz(v) ((int)v.size())
#define F first
#define S second
#define name ""

using ll = long long;
using ii = pair<int, int>;

template <class T> bool maxi(T &x, T const &y) { return x < y ? x = y, 1 : 0; }
template <class T> bool mini(T &x, T const &y) { return x > y ? x = y, 1 : 0; }

int const N = 2e5 + 5;
int const MOD = 1e9 + 7;

int PowMod(int a, int b)
{
    int res = 1;

    while (b)
    {
        if (b & 1) res = 1LL * res * a % MOD;
        a = 1LL * a * a % MOD;
        b >>= 1;
    }

    return res;
}

int inv2 = PowMod(2, MOD - 2);
int C2(int x) { return 1LL * x * (x - 1) % MOD * inv2 % MOD; }

int n, t;

int a[N];
vector<int> adj[N];

vector<int> nodes;
int sz[N], par[N];

void DFS(int u, int p)
{
    sz[u] = 1;
    nodes.push_back(u);

    for (auto &v : adj[u]) if (v != p && a[v] <= t && !sz[v])
    {
        par[v] = u;
        DFS(v, u);
        sz[u] += sz[v];
    }
}

int Solve()
{
    memset(sz, 0, sizeof sz);

    int res = 0;
    FOR(u, 1, n) if (a[u] <= t && !sz[u])
    {
        nodes.clear();
        DFS(u, -1);

        for (auto &v : nodes) for (auto &z : adj[v]) if (v == par[z])
        {
            int m = sz[u] - sz[z];
            res = (res + 1LL * sz[z] * C2(m) + 1LL * C2(sz[z]) * m) % MOD;
        }
    }

    return (res + res) % MOD;
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    cin >> n >> t;
    FOR(i, 1, n) cin >> a[i];
    FOR(i, 2, n)
    {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    int res = Solve(); t--;
    cout << (res - Solve() + MOD) % MOD;

    return 0;
}