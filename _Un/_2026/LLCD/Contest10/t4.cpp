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

int const N = 3009;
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
    int Other(int p) { return p ^ u ^ v; }
};

int n, m, s, t;

Edge e[2 * N];
vector<int> adj[N];

ll d[N];
int deg[N];

int topo[N];

int dp[N][N];
int f[N];

void Dijkstra()
{
    memset(d, 0x3f, (n + 1) * sizeof(ll));
    d[s] = 0;

    priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<pair<ll, int>>> pq;
    pq.push({d[s], s});

    while (!pq.empty())
    {
        int u = pq.top().S;
        ll du = pq.top().F;
        pq.pop();

        if (du > d[u]) continue;

        for (auto &i : adj[u])
        {
            int v = e[i].Other(u), w = e[i].w;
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
        for (auto &v : adj[u]) if (!--deg[v]) q.push(v);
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
        adj[e[i].v].push_back(i);
    }

    cin >> s >> t;

    Dijkstra();
    FOR(u, 1, n) adj[u].clear();
    FOR(i, 1, m)
    {
        int u = e[i].u, v = e[i].v, w = e[i].w;
        if (d[u] + w == d[v]) adj[u].push_back(v), deg[v]++;
        if (d[v] + w == d[u]) adj[v].push_back(u), deg[u]++;
    }

    BFS();

    dp[s][s] = 1;
    FOR(i, 1, n)
    {
        int s = topo[i];
        dp[s][s] = 1;

        FOR(j, 1, n)
        {
            int u = topo[j];
            for (auto &v : adj[u]) Add(dp[s][v], dp[s][u]);
        }
    }

    f[s] = 1;
    FOR(i, 1, n)
    {
        int u = topo[i];
        if (u == s) continue;

        f[u] = 1LL * dp[s][u] * dp[s][u] % MOD;
        for (auto &v : adj[s])
        {
            f[u] = (f[u] - 1LL * dp[v][u] * dp[v][u]) % MOD;
            if (f[u] < 0) f[u] += MOD;
        }

        FOR(j, 1, i - 1)
        {
            int v = topo[j];
            if (v == s) continue;

            f[u] = (f[u] - 1LL * f[v] * dp[v][u] % MOD * dp[v][u]) % MOD;
            if (f[u] < 0) f[u] += MOD;
        }
    }

    cout << f[t];

    return 0;
}