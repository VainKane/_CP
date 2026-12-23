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
#define name "DTTDH"

using ll = long long;
using ii = pair<int, int>;

template <class T> bool maxi(T &x, T const &y) { return x < y ? x = y, 1 : 0; }
template <class T> bool mini(T &x, T const &y) { return x > y ? x = y, 1 : 0; }

int const N = 5e4 + 5;
int const LOG = 20;

int sub;

int n, q;
int a[N];
vector<int> adj[N];

int up[LOG][2 * N];
int pos[N], par[N];
int timer;

void Reset()
{
    FOR(u, 1, n) adj[u].clear();
    timer = 0;
}

bool cmp(int u, int v) { return pos[u] < pos[v]; }

void DFS(int u, int p)
{
    up[0][++timer] = u;
    pos[u] = timer;

    for (auto &v : adj[u]) if (v != p)
    {
        par[v] = u;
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

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    freopen(name".inp", "r", stdin);
    freopen(name".ans", "w", stdout);

    cin >> sub;

    int t; cin >> t;
    while (t--)
    {
        cin >> n >> q;
        Reset();

        FOR(i, 1, n) cin >> a[i];
        FOR(i, 2, n)
        {
            int u, v;
            cin >> u >> v;
            adj[u].push_back(v);
            adj[v].push_back(u);
        }

        DFS(1, -1);
        Build();

        while (q--)
        {
            int u, v;
            cin >> u >> v;

            int p = LCA(u, v);
            vector<int> nodes;

            while (u != p)
            {
                nodes.push_back(u);
                u = par[u];
            }

            while (v != p)
            {
                nodes.push_back(v);
                v = par[v];
            }

            nodes.push_back(p);

            int res = 0;
            REP(i, sz(nodes)) FOR(j, i + 1, sz(nodes) - 1)
                res += a[nodes[i]] % a[nodes[j]] == 0 || a[nodes[j]] % a[nodes[i]] == 0;

            cout << res << '\n';
        }
    }

    return 0;
}