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

int const N = 5e5 + 5;
int const M = 1e6 + 5;
int const LOG = 21;

struct FenwickTree
{
    vector<int> bit;
    int n;

    FenwickTree(int _n = 0)
    {
        n = _n;
        bit.assign(n + 5, 0);
    }

    void Update(int idx, int val) { for (; idx <= n; idx += idx & -idx) bit[idx] += val; }

    int Get(int idx)
    {
        int res = 0;
        for (; idx; idx ^= idx & -idx) res += bit[idx];
        return res;
    }

    int Get(int l, int r) { return Get(r) - Get(l - 1); }
};


int n;

int a[N];
vector<int> adj[N];

int up[LOG][2 * N];
int pos[N], node[N];
int timer = 0;

int in[N], out[N];
int ttimer = 0;

set<int> s[M];
FenwickTree bit;

map<int, int> mp[N];

bool cmp(int u, int v) { return pos[u] < pos[v]; }
void DFS(int u, int p)
{
    up[0][++timer] = u;
    pos[u] = timer;

    in[u] = ++ttimer;
    node[ttimer] = u;

    for (auto &v : adj[u]) if (v != p)
    {
        DFS(v, u);
        up[0][++timer] = u;
    }

    out[u] = ttimer;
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

void Add(int u, int x)
{
    s[x].insert(in[u]);
    auto it = s[x].lower_bound(in[u]);

    int l = it != s[x].begin() ? node[*prev(it)] : 0;
    int r = next(it) != s[x].end() ? node[*next(it)] : 0; 

    bit.Update(in[u], 1);
    if (l && r) bit.Update(in[LCA(l, r)], 1);
    if (l) bit.Update(in[LCA(l, u)], -1);
    if (r) bit.Update(in[LCA(u, r)], -1);
}

void Remove(int u, int x)
{
    auto it = s[x].lower_bound(in[u]);

    int l = it != s[x].begin() ? node[*prev(it)] : 0;
    int r = next(it) != s[x].end() ? node[*next(it)] : 0; 

    bit.Update(in[u], -1);
    if (l && r) bit.Update(in[LCA(l, r)], -1);
    if (l) bit.Update(in[LCA(l, u)], 1);
    if (r) bit.Update(in[LCA(u, r)], 1);

    s[x].erase(it);
}

void Update(int u, int x, int delta)
{
    int &cnt = mp[u][x];
    cnt += delta;

    if (cnt == 1 && delta == 1) Add(u, x);
    if (cnt == 0) Remove(u, x);
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    cin >> n;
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

    bit = FenwickTree(n);
    FOR(u, 1, n) if (a[u] != -1) Update(u, a[u], 1);

    string type;
    int u, v;

    int res = 0;

    int q; cin >> q;
    while (q--) REP(i, 2)
    {
        cin >> type >> u >> v;
        if (type[0] != 'T')
        {
            u ^= res, v ^= res;
            Update(v, u, type[0] == 'B' ? 1 : -1);
        }
        else
        {
            if (pos[u] < pos[v]) swap(u, v);
            cout << (res = bit.Get(in[u], out[u])) << '\n';
        }
    }

    return 0;
}