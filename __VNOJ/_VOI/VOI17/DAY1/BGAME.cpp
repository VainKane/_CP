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
int const oo = 1e9 + 9;

struct Edge
{
    int u, v, w;
    void Input() { cin >> u >> v >> w; }
    bool operator < (Edge const other) const { return w > other.w; }
};

struct DSU
{
    vector<int> par, sz, mx;
    int n;

    void MakeSet() { FOR(i, 1, n) par[i] = i, sz[i] = 1, mx[i] = -oo; }

    DSU(int _n = 0)
    {
        n = _n;
        par = sz = mx = vector<int>(n + 5, 0);
        MakeSet();
    }

    int Find(int v) { return par[v] == v ? v : par[v] = Find(par[v]); }

    int Union(Edge e)
    {
        int u = Find(e.u), v = Find(e.v);
        if (u == v) return mx[u];

        if (sz[u] < sz[v]) swap(u, v);
        sz[u] += sz[v];
        par[v] = u;

        maxi(mx[u], max(mx[v], e.w));
        return -oo;
    }
};

int n, m;
Edge e[N];
DSU dsu;

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    cin >> n >> m;
    FOR(i, 1, m) e[i].Input();

    sort(e + 1, e + m + 1);
    dsu = DSU(n);

    int res = 0;
    FOR(i, 1, m) cout << e[i].w << ' ' << dsu.Union(e[i]) << '\n';
    cout << res;

    return 0;
}