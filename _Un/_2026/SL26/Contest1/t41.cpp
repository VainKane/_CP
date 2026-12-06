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
vector<int> vals;

#define GetId(x) (lower_bound(all(vals), (x)) - vals.begin() + 1)

struct Edge
{
    int u, v, w;
    void Input() { cin >> u >> v >> w; }
    bool operator < (Edge const other) const { return w < other.w; }
};

struct DSU
{
    vector<int> par, sz;
    ll res = 0;
    int n;

    void MakeSet() { FOR(i, 1, n) par[i] = i, sz[i] = 1; }

    DSU(int _n = 0)
    {
        n = _n;
        par.assign(n + 5, 0);
        sz.assign(n + 5, 0);
        MakeSet();
    }

    int Find(int v) { return par[v] == v ? v : par[v] = Find(par[v]); }

    void Union(Edge e)
    {
        int u = Find(e.u), v = Find(e.v);
        if (u == v) return;

        if (sz[u] < sz[v]) swap(u, v);
        res += 1LL * vals[e.w - 1] * sz[u] * sz[v];

        sz[u] += sz[v];
        par[v] = u;
    }
};

int n, q;
Edge edges[N];
DSU dsu;

int l[N], r[N];
ll pre[3 * N];

void Compress()
{
    FOR(i, 2, n) vals.push_back(edges[i].w);
    FOR(i, 1, q)
    {
        vals.push_back(l[i]);
        vals.push_back(r[i]);
    }

    sort(all(vals));
    vals.erase(unique(all(vals)), vals.end());

    FOR(i, 2, n) edges[i].w = GetId(edges[i].w);
    FOR(i, 1, q) l[i] = GetId(l[i]), r[i] = GetId(r[i]);
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    cin >> n >> q;
    FOR(i, 2, n) edges[i].Input();
    FOR(i, 1, q) cin >> l[i] >> r[i];

    sort(edges + 2, edges + n + 1);
    Compress();
    dsu = DSU(n);

    int j = 2;
    FOR(i, 1, sz(vals))
    {
        for (; j <= n && edges[j].w <= i; j++) dsu.Union(edges[j]);
        pre[i] = dsu.res;
    }

    FOR(i, 1, q)
    {
        ll res = pre[r[i]] - pre[l[i] - 1];
        cout << res << '\n';
    }

    return 0;
}