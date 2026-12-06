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
int const oo = 1e9 + 9;

int n, m;
vector<int> adj[N];

int d1[N], d2[N];
int d[N];

void BFS(int s, int d[])
{
    memset(d, 0x3f, (n + 1) * sizeof(int));
    d[s] = 0;

    queue<int> q;
    q.push(s);

    while (!q.empty())
    {
        int u = q.front(); q.pop();
        
        for (auto &v : adj[u]) if (d[v] > oo)
        {
            d[v] = d[u] + 1;
            q.push(v);
        }
    }
}

void Dijkstra()
{
    memset(d, 0x3f, sizeof d);

    priority_queue<ii, vector<ii>, greater<ii>> pq;
    FOR(u, 1, n) pq.push({d[u] = d1[u] + d2[u], u});

    while (!pq.empty())
    {
        int u = pq.top().S, du = pq.top().F;
        pq.pop();

        if (du > d[u]) continue;
        for (auto &v : adj[u]) if (mini(d[v], d[u] + 1)) pq.push({d[v], v});
    }
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    cin >> n >> m;
    FOR(i, 1, m)
    {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    BFS(1, d1), BFS(2, d2);
    Dijkstra();

    FOR(u, 3, n) cout << d[u] << ' ';

    return 0;
}