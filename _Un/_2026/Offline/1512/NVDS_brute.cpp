#pragma GCC optimize("O3,unroll-loops")

#include <bits/stdc++.h>
#include <cassert>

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
#define name "NVDS"

using ll = long long;
using ii = pair<int, int>;

template <class T> bool maxi(T &x, T const &y) { return x < y ? x = y, 1 : 0; }
template <class T> bool mini(T &x, T const &y) { return x > y ? x = y, 1 : 0; }

int const N = 1e5 + 5;
ll const oo = 1e18 + 17;
int const LOG = 20;

int n;
vector<ii> adj[N];

vector<int> nodes[3];
int sz[3];

int up[LOG][2 * N];
int pos[N];
int timer = 0;

ll d[N];
int res[N];

bool cmp(int u, int v) { return pos[u] < pos[v]; }

void DFS(int u, int p)
{
    up[0][++timer] = u;
    pos[u] = timer;

    for (auto &e : adj[u])
    {
        int v = e.F, w = e.S;
        if (v == p) continue;

        d[v] = d[u] + w;
        DFS(v, u);
        up[0][++timer] = u;
    }
}

void Build()
{
    FOR(j, 1, 31 - __builtin_clz(timer)) FOR(i, 1, timer - MK(j) + 1)
        up[j][i] = min(up[j - 1][i], up[j - 1][i + MK(j - 1)], cmp);
}

int LCA(int u, int v)
{
    u = pos[u], v = pos[v];
    if (u > v) swap(u, v);

    int k = 31 - __builtin_clz(v - u + 1);
    return min(up[k][u], up[k][v - MK(k) + 1], cmp);
}

ll Dist(int u, int v) { return d[u] + d[v] - 2 * d[LCA(u, v)]; }

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    freopen(name".inp", "r", stdin);
    freopen(name".ans", "w", stdout);

    cin >> n;
    FOR(i, 2, n)
    {
        int u, v, w;
        cin >> u >> v >> w;
        u++, v++;
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    }

    REP(i, 3)
    {
        cin >> sz[i];
        nodes[i].assign(sz[i], 0);
        REP(j, sz[i]) cin >> nodes[i][j], nodes[i][j]++;
    }

    DFS(1, -1);
    Build();

    REP(i, sz[0]) REP(j, sz[1]) REP(k, sz[2])
    {
        ll mn = oo;
        FOR(u, 1, n) mini(mn, Dist(u, nodes[0][i]) + Dist(u, nodes[1][j]) + Dist(u, nodes[2][k]));
        
        int cnt = 0;
        FOR(u, 1, n)
        {
            bool haha = Dist(u, nodes[0][i]) + Dist(u, nodes[1][j]) + Dist(u, nodes[2][k]) == mn;
            res[u] += haha;

            if (haha) assert(++cnt <= 1);
        }
    }

    FOR(u, 1, n) cout << res[u] << ' ';

    return 0;
}