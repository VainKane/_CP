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
int const LOG = 20;

int const BK = 447;
int const GR = N / BK + 5;

int bkId[2 * N];
int bkL[GR], bkR[GR], bkCnt[GR];

struct Query
{
    int l, r, id;

    bool operator < (Query const other) const
    {
        if (bkId[l] != bkId[other.l]) return bkId[l] < bkId[other.l];
        return bkId[l] & 1 ? r < other.r : r > other.r;
    }
};

int n, q;
vector<ii> adj[N];

int in[N], out[N];
int node[2 * N], par[N];

int up[LOG][2 * N];
int pos[N];

int timer, ttimer;

Query qr[N];
int cnt[N];

int res[N];

void Init()
{
    FOR(i, 1, 2 * n)
    {
        int id = bkId[i] = (i - 1) / BK + 1;
        if (!bkL[id]) bkL[id] = i;
        bkR[id] = i;
    }
}

bool cmp(int u, int v) { return pos[u] < pos[v]; }

void DFS(int u, int p)
{
    in[u] = ++ttimer;
    node[ttimer] = u;

    up[0][u] = ++timer;
    pos[u] = timer;

    for (auto &e : adj[u])
    {
        int v = e.F, w = e.S;
        if (v == p) continue;

        par[v] = w;
        DFS(v, u);
        up[0][++timer] = u;
    }

    out[u] = ++ttimer;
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

void Update(int u, int delta)
{
    if (u == 1 || par[u] > n) return;

    int w = par[u];
    cnt[w] += delta;

    bkCnt[bkId[w]] -= cnt[w] == 0;
    bkCnt[bkId[w]] += cnt[w] == 1 && delta == 1;
}

int Get()
{
    FOR(id, bkId[1], bkId[n]) if (bkCnt[id] != BK) FOR(i, bkL[id], bkR[id]) if (!cnt[i]) return i; 
    return -1;
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    cin >> n >> q;
    FOR(i, 2, n)
    {
        int u, v, w;
        cin >> u >> v >> w;
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    }

    Init();
    DFS(1, -1);
    Build();

    FOR(i, 1, q)
    {
        int u, v;
        cin >> u >> v;

        if (in[u] > in[v]) swap(u, v);
        int p = LCA(u, v);

        if (u == p) qr[i] = {in[u] + 1, in[v], i};
        else qr[i] = {out[u], in[v], i};
    }

    // sort(qr + 1, qr + q + 1);

    int l = 1, r = 0;
    FOR(i, 1, q)
    {
        while (r < qr[i].r) Update(node[++r], 1);
        while (r > qr[i].r) Update(node[r--], -1);

        while (l > qr[i].l) Update(node[--l], 1);
        while (l < qr[i].l) Update(node[l++], -1);

        res[qr[i].id] = Get();
    }

    FOR(i, 1, q) cout << res[i] << '\n';

    return 0;
}