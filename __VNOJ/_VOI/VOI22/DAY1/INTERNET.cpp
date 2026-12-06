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
#define name "INTERNET"

using ll = long long;
using ii = pair<int, int>;

template <class T> bool maxi(T &x, T const &y) { return x < y ? x = y, 1 : 0; }
template <class T> bool mini(T &x, T const &y) { return x > y ? x = y, 1 : 0; }

int const N = 1e5 + 5;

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

int n, s, k;
int x[N], y[N];

namespace Sub1
{
    bool CheckSub() { return n <= 1000; }

    int const N = 1009;

    vector<int> adj[N];
    int d[N][N];

    int id[N];
    int cc = 0;

    DSU dsu;

    void BFS(int s)
    {
        queue<int> q;
        q.push(s);

        id[s] = cc;
        while (!q.empty())
        {
            int u = q.front(); q.pop();
            for (auto &v : adj[u]) if (!id[v]) id[v] = cc, q.push(v);
        }
    }

    void Process()
    {
        FOR(i, 1, n) FOR(j, i + 1, n)
        {
            d[i][j] = abs(x[i] - x[j]) + abs(y[i] - y[j]);
            if (d[i][j] > s) continue;

            adj[i].push_back(j);
            adj[j].push_back(i);
        }

        FOR(i, 1, n) if (!id[i]) cc++, BFS(i);

        vector<ii> edges;
        FOR(i, 1, n) FOR(j, i + 1, n) if (id[i] != id[j]) edges.push_back({i, j});
        sort(all(edges), [](ii a, ii b) { return d[a.F][a.S] < d[b.F][b.S]; });

        dsu = DSU(n);

        ll res = 0;
        int cnt = 0;

        for (auto &e : edges) if (dsu.Union(id[e.F], id[e.S]))
        {
            res += d[e.F][e.S];
            if (++cnt == k) break;
        }

        cout << res;
    }
}

namespace Sub2
{
    bool CheckSub() { return true; }

    int id[N];

    int Dist(int i, int j) { return abs(x[i] - x[j]) + abs(y[i] - y[j]); }
    void Process()
    {
        FOR(i, 1, n) id[i] = i;
        sort(id + 1, id + n + 1, [](int i, int j)
        {
            if (x[i] != x[j]) return x[i] < x[j];
            return y[i] < y[j];
        });

        vector<int> e;
        FOR(i, 2, n) if (Dist(id[i], id[i - 1]) > s) e.push_back(Dist(id[i], id[i - 1]));
        sort(all(e));

        ll res = 0;
        REP(i, k) res += e[i];
        cout << res;
    }
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    freopen(name".inp", "r", stdin);
    freopen(name".out", "w", stdout);

    cin >> n >> s >> k;
    FOR(i, 1, n) cin >> x[i] >> y[i];

    if (Sub1::CheckSub()) return Sub1::Process(), 0;
    if (Sub2::CheckSub()) return Sub2::Process(), 0;

    return 0;
}