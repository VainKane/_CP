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
#define name "FBUY"

using ll = long long;
using ii = pair<int, int>;

template <class T> bool maxi(T &x, T const &y) { return x < y ? x = y, 1 : 0; }
template <class T> bool mini(T &x, T const &y) { return x > y ? x = y, 1 : 0; }

int const N = 2e5 + 5;
int const MOD = 998244353;
int const LOG = 20;
int const K = 22;

int n, k, q;

int a[N], c[K];
vector<int> adj[N];

int up[LOG][2 * N];
int pos[N];
int timer = 0;

int d[K][N];

bool cmp(int u, int v) { return pos[u] < pos[v]; }

void DFSPrepare(int u, int p)
{
    up[0][++timer] = u;
    pos[u] = timer;

    for (auto &v : adj[u]) if (v != p)
    {
        DFSPrepare(v, u);
        up[0][++timer] = u;
    }
}

void Build()
{
    FOR(j, 1, 31 - __builtin_clz(timer)) FOR(i, 1, timer - MK(j) + 1)
        up[j][i] = min(up[j - 1][i], up[j - 1][i + MK(j - 1)], cmp);
}

void DFS(int u, int p)
{
    for (auto &v : adj[u]) if (v != p)
    {
        FOR(i, 1, k) d[i][v] = d[i][u] + (a[v] == i);
        DFS(v, u);
    }
}

int LCA(int u, int v)
{
    u = pos[u], v = pos[v];
    if (u > v) swap(u, v);

    int k = 31 - __builtin_clz(v - u + 1);
    return min(up[k][u], up[k][v - MK(k) + 1], cmp);
}

int Solve()
{
    FOR(i, 1, k) d[i][1] = a[1] == i;    
    DFS(1, -1);

    int res = 0;
    FOR(u, 1, n) FOR(v, u + 1, n) FOR(i, 1, k)
    {
        int p = LCA(u, v);
        int cnt = d[i][u] + d[i][v] - 2 * d[i][p] + (a[p] == i);
        res = (res + 1LL * c[i] * cnt % MOD * cnt) % MOD;
    }

    return res;
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    freopen(name".inp", "r", stdin);
    freopen(name".out", "w", stdout);

    cin >> n >> k >> q;
    FOR(i, 1, n) cin >> a[i];
    FOR(i, 1, k) cin >> c[i];

    FOR(i, 2, n)
    {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    DFSPrepare(1, -1);
    Build();

    cout << Solve() << '\n';

    while (q--)
    {
        int idx, val;
        cin >> idx >> val;

        a[idx] = val;
        cout << Solve() << '\n';
    }

    return 0;
}