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

int const N = 2009;
int const oo = 1e9 + 9;

int n, m, q;
ii adj[N][N];
int pt[N];

int d[N][N];
int f[N];

bool visited[N], mark[N];

void Dijkstra(int s, int d[])
{
    memset(d, 0x3f, (n + 1) * sizeof(int));
    d[s] = 0;

    priority_queue<ii, vector<ii>, greater<ii>> pq;
    pq.push({d[s], s});

    while (!pq.empty())
    {
        int u = pq.top().S, du = pq.top().F;
        pq.pop();

        if (du > d[u]) continue;

        REP(i, pt[u])
        {
            int v = adj[u][i].F, w = adj[u][i].S;
            if (mini(d[v], d[u] + w)) pq.push({d[v], v});
        }
    }
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    cin >> n >> m >> q;
    FOR(i, 1, m)
    {
        int u, v, w;
        cin >> u >> v >> w;
        adj[u][pt[u]++] = {v, w};
        mark[v] = true;
    }

    mark[1] = true;
    FOR(u, 1, n) if (mark[u]) Dijkstra(u, d[u]);

    memset(f, 0x3f, sizeof f);
    FOR(u, 1, n) REP(i, pt[u])
    {
        int v = adj[u][i].F;
        FOR(s, 1, n) mini(f[s], d[1][u] + d[v][s]);
    }

    while (q--)
    {
        int s, t;
        cin >> s >> t;
        cout << min(d[1][s], f[s] + t) << '\n';
    }

    return 0;
}