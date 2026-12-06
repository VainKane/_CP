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

int const N = 5e4 + 5;
int const LOG = 20;

int const BK = 223;
int const GR = N / BK + 5;
int bkId[N];

int n, q;

int a[N];
vector<int> adj[N];

int h[N], par[N];

vector<int> hv;
int d[GR][N];
int pre[GR][N];

int up[LOG][2 * N], pos[N];
int timer = 0;

int in[N], out[N];
int node[N];
int ttimer = 0;

int cnt[N];

bool cmp(int u, int v) { return pos[u] < pos[v]; }
void DFSPrepare(int u, int p)
{
    up[0][++timer] = u;
    pos[u] = timer;

    in[u] = ++ttimer;
    node[ttimer] = u;

    for (auto &v : adj[u]) if (v != p)
    {
        h[v] = h[u] + 1;
        par[v] = u;
        REP(i, sz(hv)) d[i][v] = d[i][u] + (a[v] == hv[i]);

        DFSPrepare(v, u);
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

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    cin >> n >> q;
    FOR(i, 1, n) cin >> a[i], cnt[a[i]]++;
    FOR(i, 2, n)
    {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    FOR(i, 1, n) if (cnt[i] > BK) hv.push_back(i);
    REP(i, sz(hv)) if (a[1] == hv[i]) d[i][1] = 1;

    DFSPrepare(1, -1);
    Build();

    REP(id, sz(hv)) FOR(i, 1, n) pre[id][i] = pre[id][i - 1] + (a[node[i]] == hv[id]);
    memset(cnt, 0, sizeof cnt);

    while (q--)
    {
        int type, u, v;
        cin >> type >> u;

        ii mx = {0, 0};
        int k;

        auto Add = [&mx](int l, int r, int delta) { FOR(i, l, r) maxi(mx, {cnt[a[node[i]]] += delta, a[node[i]]}); };
        auto Get = [](int i, int l, int r)
        {
            if (l > r) return 0;
            return pre[i][r] - pre[i][l - 1];
        };

        if (type == 1)
        {
            k = (out[u] - in[u] + 1) / 2 + 1;
            if (k <= BK)
            {
                Add(in[u], out[u], 1);
                Add(in[u], out[u], -1);
            }
            else REP(i, sz(hv)) maxi(mx, {Get(i, in[u], out[u]), hv[i]});
        }
        else if (type == 2)
        {
            k = (n - (out[u] - in[u] + 1)) / 2 + 1;
            if (k <= BK)
            {
                Add(1, in[u] - 1, 1), Add(out[u] + 1, n, 1);
                Add(1, in[u] - 1, -1), Add(out[u] + 1, n, -1);
            }
            else REP(i, sz(hv)) maxi(mx, {Get(i, 1, in[u] - 1) + Get(i, out[u] + 1, n), hv[i]});
        }
        else
        {
            cin >> v;
            int p = LCA(u, v);
            k = (h[u] + h[v] - 2 * h[p] + 1) / 2 + 1;

            if (k <= BK)
            {
                int x = u, y = v;

                while (x != p) maxi(mx, {++cnt[a[x]], a[x]}), x = par[x];
                while (y != p) maxi(mx, {++cnt[a[y]], a[y]}), y = par[y];
                maxi(mx, {++cnt[a[p]], a[p]});

                x = u, y = v;
                while (x != p) cnt[a[x]] = 0, x = par[x];
                while (y != p) cnt[a[y]] = 0, y = par[y];
                cnt[a[p]] = 0;
            }
            else REP(i, sz(hv)) maxi(mx, {d[i][u] + d[i][v] - 2 * d[i][p] + (a[p] == hv[i]), hv[i]});
        }

        cout << (mx.F >= k ? mx.S : -1) << '\n';
    }

    return 0;
}