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
int const BK = 316;
int bkId[2 * N];

struct Query
{
    int l, r, p, id;

    bool operator < (Query const other) const
    {
        if (bkId[l] != bkId[other.l]) return bkId[l] < bkId[other.l];
        return (bkId[l] & 1) ? r < other.r : r > other.r;
    }
};

int sub;

int n, q;
int a[N], id[N];
vector<int> adj[N];

int in[N], out[N];
int node[2 * N], pos[N];

int up[LOG][2 * N];
int ttimer, timer;

Query qr[N];

vector<int> divs[N];
bool mark[N];

int res[N];
int cur = 0;

void Sieve()
{
    FOR(i, 2, sqrt(5e4)) for (int j = i * i; j <= 5e4; j += i)
    {
        divs[j].push_back(i);
        if (i * i != j) divs[j].push_back(j / i);
    }

    FOR(i, 1, 5e4)
    {
        for (int j = 2 * i; j <= 5e4; j += i) divs[i].push_back(j);
        if (i != 1) divs[i].push_back(1);
    }
}

void Reset()
{
    memset(mark, 0, (n + 1) * sizeof (bool));
    FOR(u, 1, n) adj[u].clear();
    ttimer = timer = cur = 0;
}

bool cmp(int u, int v) { return pos[u] < pos[v]; }

void DFS(int u, int p)
{
    in[u] = ++ttimer;
    node[ttimer] = u;

    up[0][++timer] = u;
    pos[u] = timer;

    for (auto &v : adj[u]) if (v != p)
    {
        DFS(v, u);
        up[0][++timer] = u;
    }

    out[u] = ++ttimer;
    node[ttimer] = u;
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

void Toggle(int val)
{
    mark[val] ^= 1;
    for (auto &x : divs[val]) if (mark[x]) cur += mark[val] ? 1 : -1;
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    freopen(name".inp", "r", stdin);
    freopen(name".out", "w", stdout);

    FOR(i, 1, 1e5) bkId[i] = (i - 1) / BK + 1;
    Sieve();

    cin >> sub;

    int t; cin >> t;
    while (t--)
    {
        cin >> n >> q;

        FOR(i, 1, n) cin >> a[i], id[a[i]] = i;
        FOR(i, 2, n)
        {
            int u, v;
            cin >> u >> v;
            adj[u].push_back(v);
            adj[v].push_back(u);
        }

        DFS(1, -1);
        Build();

        FOR(i, 1, q)
        {
            int u, v;
            cin >> u >> v;

            if (in[u] > in[v]) swap(u, v);
            int p = LCA(u, v);

            if (u == p) qr[i] = {in[u], in[v], 0, i};
            else qr[i] = {out[u], in[v], p, i};
        }

        sort(qr + 1, qr + q + 1);

        int l = 1, r = 0;
        FOR(i, 1, q)
        {
            while (r < qr[i].r) Toggle(a[node[++r]]);
            while (r > qr[i].r) Toggle(a[node[r--]]);

            while (l > qr[i].l) Toggle(a[node[--l]]);
            while (l < qr[i].l) Toggle(a[node[l++]]);

            Toggle(a[qr[i].p]);
            res[qr[i].id] = cur;
            Toggle(a[qr[i].p]);
        }

        FOR(i, 1, q) cout << res[i] << '\n';
        Reset();
    }

    return 0;
}