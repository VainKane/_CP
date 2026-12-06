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

int const M = 5e5 + 5;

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

struct Edge
{
    int u, v;
    ll w;
    bool c;

    void Input(int s) { cin >> u >> v >> w; c = (u == s || v == s); }
    bool operator < (Edge const other) { return w < other.w; }
};

int n, m, s, k;

vector<Edge> e1, e2;
DSU dsu;

pair<ll, int> Get(ll c)
{
    vector<Edge> edges;
    dsu = DSU(n);

    for (auto &e : e1) edges.push_back({e.u, e.v, e.w + c, 1});
    edges.insert(edges.end(), all(e2));

    sort(all(edges));

    pair<ll, int> res = {0, 0};
    for (auto &e : edges) if (dsu.Union(e.u, e.v)) res.F += e.w, res.S += e.c;
    return res;
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    cin >> n >> m >> s >> k;
    FOR(i, 1, m)
    {
        Edge e; e.Input(s);
        if (e.u == s || e.v == s) e1.push_back(e);
        else e2.push_back(e);
    }

    sort(all(e1)); sort(all(e2));

    ll l = -5e9, r = 5e9;
    ll pen = 0;

    while (l <= r)
    {
        ll mid = l + r >> 1;
        auto val = Get(mid);

        if (val.S >= k) pen = mid, l = mid + 1;
        else r = mid - 1;
    }

    auto val = Get(pen);

    if (val.S != k) cout << "Impossible";
    else cout << val.F - k * pen;

    return 0;
}