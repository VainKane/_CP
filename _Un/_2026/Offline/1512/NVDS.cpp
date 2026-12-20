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

int nodes[3][N];
int sz[3];

namespace Sub2
{
    bool CheckSub() { return n <= 200; }
    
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
    ll Dist(int z, int i, int j, int k) { return Dist(z, nodes[0][i]) + Dist(z, nodes[1][j]) + Dist(z, nodes[2][k]); }
    
    void Process()
    {        
        DFS(1, -1);
        Build();
        
        int can[6];
        REP(i, sz[0]) REP(j, sz[1]) REP(k, sz[2])
        {
            can[0] = nodes[0][i], can[1] = nodes[1][j], can[2] = nodes[2][k];
        
            can[3] = LCA(can[0], can[1]);
            can[4] = LCA(can[1], can[2]);
            can[5] = LCA(can[0], can[2]);
        
            pair<ll, int> mn = {oo, 0};
            REP(id, 6) mini(mn, {Dist(can[id], i, j, k), can[id]});
            res[mn.S]++;
        }
        
        FOR(u, 1, n) cout << res[u] << ' ';
    }
}

namespace Sub3
{
    bool CheckSub() { return true; }

    bool mark[3][N];
    int pre[3][N], suf[3][N];

    ll res[N];

    void Process()
    {
        REP(i, 3)
        {
            REP(j, sz[i]) mark[i][nodes[i][j]] = 1;
            FOR(j, 1, n) pre[i][j] = pre[i][j - 1] + mark[i][j];
            FORD(j, n, 1) suf[i][j] = suf[i][j + 1] + mark[i][j];
        }

        REP(i, 3) REP(j, 3) if (i != j) REP(k, 3) if (k != i && k != j) REP(id, sz[i])
        {
            int u = nodes[i][id];
            res[u] += (ll)pre[j][u - 1] * suf[k][u + 1];
            if (i < j && mark[i][u] & mark[j][u])
            {
                res[u] += pre[k][u - 1] + suf[k][u + 1];
                res[u] += j < k && mark[k][u];
            }
        }

        FOR(u, 1, n) cout << res[u] << ' ';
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
        int u, v, w;
        cin >> u >> v >> w;
        u++, v++;
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    }

    REP(i, 3)
    {
        cin >> sz[i];
        REP(j, sz[i]) cin >> nodes[i][j], nodes[i][j]++;
    }

    if (Sub2::CheckSub()) return Sub2::Process(), 0;
    if (Sub3::CheckSub()) return Sub3::Process(), 0;

    return 0;
}