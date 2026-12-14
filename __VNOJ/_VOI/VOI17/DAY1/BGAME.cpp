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

int const N = 1e5 + 5;
int const LOG = 20;
int const oo = 1e9 + 9;

struct Edge
{
    int u, v, w;
    void Input() { cin >> u >> v >> w; }
    bool operator < (Edge const other) const { return w > other.w; }
};

struct DSU
{
    vector<int> par, sz;
    int n;

    void MakeSet() { FOR(i, 1, n) par[i] = i, sz[i] = 1; }

    DSU(int _n = 0)
    {
        n = _n;
        par = sz = vector<int>(n + 5, 0);
        MakeSet();
    }

    int Find(int v) { return par[v] == v ? v : par[v] = Find(par[v]); }

    bool Union(int u, int v)
    {
        u = Find(u), v = Find(v);
        if (u == v) return false;

        if (sz[u] < sz[v]) swap(u, v);
        sz[u] += sz[v];
        par[v] = u;

        return true;
    }
};

int n, m;

Edge e[N];
DSU dsu;

vector<ii> adj[N];
vector<int> edges;

int up[LOG + 1][N];
int mx[LOG + 1][N];

int h[N];

void DFS(int u, int p)
{
    for (auto &e : adj[u])
    {
        int v = e.F, w = e.S;
        if (v == p) continue;

        h[v] = h[u] + 1;
        up[0][v] = u, mx[0][v] = w;

        FOR(j, 1, LOG)
        {
            up[j][v] = up[j - 1][up[j - 1][v]];
            mx[j][v] = max(mx[j - 1][v], mx[j - 1][up[j - 1][v]]);
        }

        DFS(v, u);
    }
}

int LCA(int u, int v)
{
    if (h[u] < h[v]) swap(u, v);
    FORD(i, LOG, 0) if (h[up[i][u]] >= h[v]) u = up[i][u];
    if (u == v) return u;

    FORD(i, LOG, 0) if (up[i][u] != up[i][v])
        u = up[i][u], v = up[i][v];

    return up[0][u];
}

int Get(int u, int p)
{
    int res = 0;
    if (u == p) return 0;

    FORD(i, LOG, 0) if (h[up[i][u]] > h[p])
        maxi(res, mx[i][u]), u = up[i][u];
    
    return max(res, mx[0][u]);
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    cin >> n >> m;
    FOR(i, 1, m) e[i].Input();

    sort(e + 1, e + m + 1);
    dsu = DSU(n);

    FOR(i, 1, m)
    {
        int &u = e[i].u, &v = e[i].v, w = e[i].w;
        if (dsu.Union(u, v))
        {
            adj[u].push_back({v, w});
            adj[v].push_back({u, w});
        }
        else edges.push_back(i);
    }

    FOR(u, 1, n) if (!h[u])
    {
        h[u] = 1;
        DFS(u, -1);
    }

    int res = 0;
    for (auto &i : edges)
    {
        int u = e[i].u, v = e[i].v, w = e[i].w, p = LCA(u, v);
        maxi(res, w + max({w, Get(u, p), Get(v, p)}));
    }

    cout << res;

    return 0;
}