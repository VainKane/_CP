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
    bool operator < (Edge const other) const { return w < other.w; }
};

int n, m, s, k;

vector<Edge> e1, e2;

Edge edges[M];
DSU dsu;

int cnt = 0;

pair<ll, int> Get(ll c)
{
    dsu.MakeSet();

    int i = 0, j = 0, pt = 0;
    while (pt < m)
    {
        if (i < sz(e1) && (j == sz(e2) || e1[i].w + c < e2[j].w))
            edges[pt++] = {e1[i].u, e1[i].v, e1[i++].w + c, 1};
        else edges[pt++] = e2[j++];
    }

    pair<ll, int> res = {0, 0};
    cnt = 0;

    REP(i, m)
    {
        if (cnt == n - 1) break;
        if (dsu.Union(edges[i].u, edges[i].v))
            res.F += edges[i].w, res.S += edges[i].c, cnt++;
    }

    return res;
}

bool NoSolution()
{
    if (sz(e1) < k) return true;
    for (auto &e : e2) dsu.Union(e.u, e.v);

    int cc = 0;
    FOR(u, 1, n) cc += u != s && dsu.Find(u) == u;
    return cc > k;
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    cin >> n >> m >> s >> k;
    FOR(i, 1, m)
    {
        Edge e; e.Input(s);
        if (e.c) e1.push_back(e);
        else e2.push_back(e);
    }

    sort(all(e1)); sort(all(e2));
    dsu = DSU(n);

    if (NoSolution()) return !(cout << "Impossible");

    ll l = -5e9, r = 5e9;
    ll res = 0;

    while (l <= r)
    {
        ll mid = l + r >> 1;
        auto val = Get(mid);

        if (val.S <= k) res = val.F - k * mid, r = mid - 1;
        else l = mid + 1;
    }

    cout << res;

    return 0;
}