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
#define name "NETW"

using ll = long long;
using ii = pair<int, int>;

template <class T> bool maxi(T &x, T const &y) { return x < y ? x = y, 1 : 0; }
template <class T> bool mini(T &x, T const &y) { return x > y ? x = y, 1 : 0; }

int const N = 1e5 + 5;
int const MOD = 998244353;
int const oo = 1e9 + 9;

void Add(int &x, int const &y, int delta)
{
    x += delta * y;
    if (x >= MOD) x -= MOD;
    if (x < 0) x += MOD;
}

int n;
vector<ii> adj[N];

int sz[N];
bool del[N];

int d[N], c[N];
vector<int> nodes;

int res[N];

void DFSPrepare(int u, int p)
{
    sz[u] = 1;
    for (auto &e : adj[u])
    {
        int v = e.F;
        if (v == p || del[v]) continue;

        DFSPrepare(v, u);
        sz[u] += sz[v];
    }
}

int Centroid(int u, int p, int n)
{
    for (auto &e : adj[u])
    {
        int v = e.F;
        if (v != p && !del[v] && sz[v] > n / 2) return Centroid(v, u, n);
    }

    return u;
}

void DFS(int u, int p)
{
    nodes.push_back(u);
    for (auto &e : adj[u])
    {
        int v = e.F, w = e.S;
        if (v == p || del[v]) continue;

        c[v] = min(c[u], w);
        d[v] = d[u] + 1;
        DFS(v, u);
    }
}

void Cal(int cen, int delta, int we)
{
    nodes.clear();
    c[cen] = we, d[cen] = delta == -1;

    DFS(cen, -1);
    sort(all(nodes), [](int u, int v) { return c[u] < c[v]; });

    int preC = 0, preDC = 0;
    int preDDC = 0;

    int sufDD = 0, sufD = 0;

    for (auto &u : nodes)
    {
        res[u] = (res[u] + (ll)delta * d[u] * d[u] % MOD * preC) % MOD;
        res[u] = (res[u] + (ll)delta * 2 * d[u] * preDC) % MOD;
        if (res[u] < 0) res[u] += MOD;
        Add(res[u], preDDC, delta);

        Add(preC, c[u], 1);
        preDDC = (preDDC + 1LL * d[u] * d[u] % MOD * c[u]) % MOD;
        preDC = (preDC + 1LL * d[u] * c[u]) % MOD;
    }

    reverse(all(nodes));
    REP(i, sz(nodes))
    {
        int u = nodes[i];

        res[u] = (res[u] + (ll)delta * d[u] * d[u] % MOD * c[u] % MOD * i) % MOD;
        res[u] = (res[u] + (ll)delta * c[u] * sufDD) % MOD;
        res[u] = (res[u] + (ll)delta * 2 * d[u] * c[u] % MOD * sufD) % MOD;
        if (res[u] < 0) res[u] += MOD;

        sufDD = (sufDD + 1LL * d[u] * d[u]) % MOD;
        Add(sufD, d[u], 1);
    }
}

void Solve(int u)
{
    DFSPrepare(u, -1);
    int cen = Centroid(u, -1, sz[u]);

    del[cen] = true;
    Cal(cen, 1, oo);

    for (auto &e : adj[cen])
    {
        int v = e.F, w = e.S;
        if (del[v]) continue;

        Cal(v, -1, w);
        Solve(v);
    }
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    freopen(name".inp", "r", stdin);
    freopen(name".out", "w", stdout);

    cin >> n;
    FOR(i, 2, n)
    {
        int u, v, w;
        cin >> u >> v >> w;
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    }

    Solve(1);
    FOR(u, 1, n) cout << res[u] << '\n';

    return 0;
}