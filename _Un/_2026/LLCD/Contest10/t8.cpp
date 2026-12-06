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

int const N = 1509;
int const M = 5009;
int const MOD = 1e9 + 7;

void Add(int &x, int const &y)
{
    x += y;
    if (x >= MOD) x -= MOD;
}

struct Edge
{
    int u, v, w;
    void Input() { cin >> u >> v >> w; }
};

int n, m;

Edge e[M];
vector<int> adj[N];
vector<int> dagAdj[N];

int d[N];

int deg[N], topo[N];

int f[N], g[N];
int res[M];

void Dijkstra(int s)
{
    memset(d, 0x3f, sizeof d);
    d[s] = 0;

    priority_queue<ii, vector<ii>, greater<ii>> pq;
    pq.push({d[s], s});

    while (!pq.empty())
    {
        int u = pq.top().S, du = pq.top().F;
        pq.pop();

        if (du > d[u]) continue;

        for (auto &i : adj[u])
        {
            int v = e[i].v, w = e[i].w;
            if (mini(d[v], d[u] + w)) pq.push({d[v], v});
        }
    }
}

void BFS()
{
    queue<int> q;
    FOR(u, 1, n) if (!deg[u]) q.push(u);

    int pt = 0;
    while (!q.empty())
    {
        int u = q.front(); q.pop();
        topo[++pt] = u;

        for (auto &i : dagAdj[u])
        {
            int v = e[i].v;
            if (!--deg[v]) q.push(v);
        }
    }
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    cin >> n >> m;
    FOR(i, 1, m)
    {
        e[i].Input();
        adj[e[i].u].push_back(i);
    }

    FOR(s, 1, n)
    {
        Dijkstra(s);

        FOR(u, 1, n) dagAdj[u].clear(), deg[u] = f[u] = g[u] = 0;
        FOR(i, 1, m)
        {
            int u = e[i].u, v = e[i].v, w = e[i].w;
            if (d[v] == d[u] + w) dagAdj[u].push_back(i), deg[v]++;
        }

        BFS();

        f[s] = 1;
        FOR(i, 1, n)
        {
            int u = topo[i];
            for (auto &id : dagAdj[u]) Add(f[e[id].v], f[u]);
        }

        FOR(u, 1, n) g[u] = 1;
        FORD(i, n, 1)
        {
            int u = topo[i];
            for (auto &id : dagAdj[u]) Add(g[u], g[e[id].v]);
        }

        FOR(u, 1, n) for (auto &i : dagAdj[u])
        {
            int v = e[i].v;
            res[i] = (res[i] + 1LL * f[u] * g[v]) % MOD;
        }
    }

    FOR(i, 1, m) cout << res[i] << '\n';

    return 0;
}