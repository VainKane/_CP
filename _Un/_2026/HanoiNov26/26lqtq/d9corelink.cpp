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

int const N = 1009;
ll const oo = 1e18 + 9;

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
    int u, v, w;
    bool operator < (Edge const other) const { return w < other.w; }
};

int n, m, k;
vector<ii> adj[N];

namespace Sub1
{
    bool CheckSub() { return k <= 10; }

    ll d[MK(10)][N];

    void Process()
    {
        k--;
        memset(d, 0x3f, sizeof d);

        FOR(u, 1, n)
        {
            d[0][u] = 0;
            if (u <= k) d[MK(u - 1)][u] = 0;
        }

        REP(mask, MK(k))
        {
            FOR(u, 1, n) for (int s = mask; s; s = (s - 1) & mask) mini(d[mask][u], d[mask ^ s][u] + d[s][u]);

            priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<pair<ll, int>>> pq;
            FOR(u, 1, n) if (d[mask][u] < oo) pq.push({d[mask][u], u});

            while (!pq.empty())
            {
                int u = pq.top().S;
                ll du = pq.top().F;
                pq.pop();

                if (du > d[mask][u]) continue;

                for (auto &e : adj[u])
                {
                    int v = e.F, w = e.S;
                    if (mini(d[mask][v], d[mask][u] + w)) pq.push({d[mask][v], v});
                }
            }
        }

        FOR(u, k + 1, n) cout << d[MK(k) - 1][u] << '\n';
    }
}

namespace Sub2
{
    bool CheckSub() { return n - k <= 10; }

    vector<Edge> edges, iniEdges;
    DSU dsu;

    ll res[N];

    ll Kruskal()
    {
        sort(all(edges));
        dsu = DSU(n);
        
        ll res = 0;
        for (auto &e : edges) if (dsu.Union(e.u, e.v)) res += e.w;

        int root = dsu.Find(1);
        FOR(u, 1, k) if (dsu.Find(u) != root) return oo;
        return res;
    }

    void Process()
    {
        k--;
        FOR(u, 1, k) for (auto &e : adj[u])
        {
            int v = e.F, w = e.S;
            if (u < v && v <= k) iniEdges.push_back({u, v, w}); 
        }

        memset(res, 0x3f, sizeof res);
        REP(mask, MK(n - k))
        {
            edges = iniEdges;

            for (int tmp = mask; tmp; tmp ^= tmp & -tmp)
            {
                int u = k + 1 + __builtin_ctz(tmp);
             
                for (auto &e : adj[u])
                {
                    int v = e.F, w = e.S;
                    if (v <= k || (v > u && BIT(v - k - 1, mask))) edges.push_back({u, v, w});
                }
            }

            ll cost = Kruskal();
            int root = dsu.Find(1);

            for (int tmp = mask; tmp; tmp ^= tmp & -tmp)
            {
                int u = k + 1 + __builtin_ctz(tmp);
                if (dsu.Find(u) == root) mini(res[u], cost);
            }
        }

        FOR(u, k + 1, n) cout << res[u] << '\n';
    }
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    cin >> n >> m >> k;
    FOR(i, 1, m)
    {
        int u, v, w;
        cin >> u >> v >> w;
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    }

    if (Sub1::CheckSub()) return Sub1::Process(), 0;
    if (Sub2::CheckSub()) return Sub2::Process(), 0;

    return 0;
}