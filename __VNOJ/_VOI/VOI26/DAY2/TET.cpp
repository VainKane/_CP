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
#define name "TET"

using ll = long long;
using ii = pair<int, int>;

template <class T> bool maxi(T &x, T const &y) { return x < y ? x = y, 1 : 0; }
template <class T> bool mini(T &x, T const &y) { return x > y ? x = y, 1 : 0; }

int const N = 2e5 + 5;

int n, q;
int a[N], qr[N];
vector<int> id[N];

bool mark[N];
ll res[N];

ll C2(int x) { return 1LL * x * (x - 1) / 2; }

struct DSU
{
    vector<int> par, l, r;
    vector<ll> val;
    ll res = 1;
    int n;

    void MakeSet() { FOR(i, 1, n) l[i] = r[i] = par[i] = i; res = 1; }

    DSU(int _n = 0)
    {
        n = _n;
        par = l = r = vector<int>(n + 5, 0);
        val = vector<ll>(n + 5, 0);
        MakeSet();
    }

    int Find(int v) { return par[v] == v ? v : par[v] = Find(par[v]); }

    void Union(int u, int v)
    {
        u = Find(u), v = Find(v);
        if (u == v) return;

        if (r[u] - l[u] < r[v] - l[v]) swap(u, v);

        val[u] += val[v];
        FOR(i, l[v], r[v]) val[u] += upper_bound(all(id[a[i]]), r[u]) - lower_bound(all(id[a[i]]), l[u]);

        mini(l[u], l[v]), maxi(r[u], r[v]);
        par[v] = u;

        maxi(res, C2(r[u] - l[u] + 1) - val[u] + 1);
    }
} dsu;

void Compress()
{
    vector<int> vals;

    FOR(i, 1, n) vals.push_back(a[i]);
    sort(all(vals));
    vals.erase(unique(all(vals)), vals.end());

    FOR(i, 1, n) a[i] = lower_bound(all(vals), a[i]) - vals.begin() + 1;
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    freopen(name".inp", "r", stdin);
    freopen(name".out", "w", stdout);

    cin >> n >> q;
    FOR(i, 1, n) cin >> a[i];
    FOR(i, 1, q) cin >> qr[i];

    Compress();
    FOR(i, 1, n) id[a[i]].push_back(i);

    dsu = DSU(n);

    mark[0] = mark[n + 1] = true;
    FOR(i, 1, q) mark[qr[i]] = true;
    FOR(i, 2, n) if (!mark[i] && !mark[i - 1]) dsu.Union(i, i - 1);

    FORD(i, q, 1)
    {
        res[i] = dsu.res;
        mark[qr[i]] = false;
        if (!mark[qr[i] - 1]) dsu.Union(qr[i] - 1, qr[i]);
        if (!mark[qr[i] + 1]) dsu.Union(qr[i], qr[i] + 1);
    }

    FOR(i, 1, q) cout << res[i] << '\n';

    return 0;
}