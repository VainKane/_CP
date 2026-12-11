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
#define name "TSKX"

using ll = long long;
using ii = pair<int, int>;

template <class T> bool maxi(T &x, T const &y) { return x < y ? x = y, 1 : 0; }
template <class T> bool mini(T &x, T const &y) { return x > y ? x = y, 1 : 0; }

int const N = 2e5 + 5;

int n;
vector<int> adj[N];

int f1[N], f2[N], f3[N];
int d[N];

int par[N];
int fPar[N], dPar[N];

void DFSPrepare(int u, int p)
{
    for (auto &v : adj[u]) if (v != p)
    {
        par[v] = u;
        DFSPrepare(v, u);
        int x = f1[v] + 1;

        if (x > f1[u]) f3[u] = f2[u], f2[u] = f1[u], f1[u] = x;
        else if (x > f2[u]) f3[u] = f2[u], f2[u] = x;
        else maxi(f3[u], x);

        maxi(d[u], d[v]);
    }

    maxi(d[u], f1[u] + f2[u]);
}

void DFS(int u, int p)
{
    int d1 = 0, d2 = 0;
    for (auto &v : adj[u]) if (v != p)
    {
        if (d[v] > d1) d2 = d1, d1 = d[v];
        else maxi(d2, d[v]);
    }

    for (auto &v : adj[u]) if (v != p)
    {
        int ff1 = f1[u], ff2 = f2[u];
        if (f1[v] + 1 == f1[u]) ff1 = f2[u], ff2 = f3[u];
        if (f1[v] + 1 == f2[u]) ff1 = f1[u], ff2 = f3[u];

        int dd = d[v] == d1 ? d2 : d1;

        fPar[v] = max(ff1, fPar[u]) + 1;
        dPar[v] = max({ff1 + ff2 + fPar[u] - min({ff1, ff2, fPar[u]}), dd, dPar[u]});

        DFS(v, u);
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
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    DFSPrepare(1, -1);
    DFS(1, -1);

    int res = 0;
    FOR(u, 1, n)
    {
        int cnt = 0;
        for (auto &v : adj[u]) cnt += 1 + ((v == par[u] ? dPar[u] : d[v]) & 1);
        maxi(res, cnt);
    }

    cout << res;

    return 0;
}