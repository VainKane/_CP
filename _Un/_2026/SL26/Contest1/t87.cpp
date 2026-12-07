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

int const N = 2.5e5 + 5;
int const MOD = 1e9 + 9;

int n, x, y, m;
vector<ii> adj[N];

ll dx[N], dy[N];
int id[N];

void Dijkstra(int s, ll d[])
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

        for (auto &e : adj[u])
        {
            int v = e.F, w = e.S;
            if (mini(d[v], d[u] + w)) pq.push({d[v], v});
        }
    }
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    cin >> n >> x >> y >> m;
    FOR(i, 1, m)
    {
        int u, v, w;
        cin >> u >> v >> w;
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    }

    Dijkstra(x, dx), Dijkstra(y, dy);

    FOR(u, 1, n) id[u] = u;
    sort(id + 1, id + n + 1, [](int u, int v) { return dx[u] - dy[u] < dx[v] - dy[v]; });

    int res = (ll)dx[y] * ((n * (n - 1LL) / 2) % MOD) % MOD;
    int pre = 0;

    FOR(i, 1, n)
    {
        int u = id[i];
        res = (res + (i - 1LL) * dy[u] + pre) % MOD;
        pre = (pre + dx[u]) % MOD;
    }

    cout << res;

    return 0;
}