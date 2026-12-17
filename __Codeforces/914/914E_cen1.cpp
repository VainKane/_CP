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

int const N = 2e5 + 5;

int n;
vector<int> adj[N];

string s;
int d[N];

int in[N], out[N];
int sz[N], node[N];
int timer = 0;

bool del[N];

int cnt[MK(20)];

ll f[N], res[N];

void DFSPrepare(int u, int p)
{
    sz[u] = 1;
    for (auto &v : adj[u]) if (v != p && !del[v])
    {
        DFSPrepare(v, u);
        sz[u] += sz[v];
    }
}

int Centroid(int u, int p, int n)
{
    for (auto &v : adj[u]) if (v != p && !del[v] && sz[v] > n / 2) return Centroid(v, u, n);
    return u;
}

void DFS(int u, int p)
{
    in[u] = ++timer;
    node[timer] = u;

    for (auto &v : adj[u]) if (v != p && !del[v])
    {
        d[v] = d[u] ^ MK(s[v] - 'a');
        DFS(v, u);
    }

    out[u] = timer;
}

void DFSF(int u, int p)
{
    for (auto &v : adj[u]) if (v != p && !del[v])
    {
        DFSF(v, u);
        f[u] += f[v];
    }
}

void Solve(int u)
{
    DFSPrepare(u, -1);
    int cen = Centroid(u, -1, sz[u]);

    d[cen] = timer = 0;
    del[cen] = true;
    DFS(cen, -1);

    for (auto &v : adj[cen]) if (!del[v])
    {
        FOR(i, in[v], out[v])
        {
            int z = node[i];
            int x = d[z] ^ MK(s[cen] - 'a');

            f[z] += cnt[x];
            REP(j, 20) f[z] += cnt[x ^ MK(j)];

            f[cen] -= cnt[x];
            REP(j, 20) f[cen] -= cnt[x ^ MK(j)];
        }

        FOR(i, in[v], out[v]) cnt[d[node[i]]]++;
    }

    FOR(i, in[cen] + 1, out[cen]) cnt[d[node[i]]]--;

    reverse(all(adj[cen]));
    cnt[d[cen]]++;

    for (auto &v : adj[cen]) if (!del[v])
    {
        FOR(i, in[v], out[v])
        {
            int z = node[i];

            int x = d[z] ^ MK(s[cen] - 'a');

            f[z] += cnt[x];
            REP(j, 20) f[z] += cnt[x ^ MK(j)];
        }

        FOR(i, in[v], out[v]) cnt[d[node[i]]]++;
    }

    DFSF(cen, -1);
    FOR(i, in[cen], out[cen]) res[node[i]] += f[node[i]], f[node[i]] = 0;

    FOR(i, in[cen], out[cen]) cnt[d[node[i]]]--;
    for (auto &v : adj[cen]) if (!del[v]) Solve(v);
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    cin >> n;
    FOR(i, 2, n)
    {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    cin >> s;
    s = " " + s;

    Solve(1);
    FOR(u, 1, n) cout << res[u] + 1 << ' ';

    return 0;
}