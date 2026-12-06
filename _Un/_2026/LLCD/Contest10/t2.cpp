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
ll const oo = 1e18 + 9;

struct State
{
    int u; bool par; ll du;
    bool operator < (State const other) const { return du > other.du; }
};

int n, m, p;
vector<ii> adj[2][N];

ll d[2][N];

void Dijkstra()
{
    memset(d, 0x3f, sizeof d);
    d[0][1] = 0;

    priority_queue<State> pq;
    pq.push({1, 0, d[0][1]});

    while (!pq.empty())
    {
        int u = pq.top().u;
        bool par = pq.top().par;
        ll du = pq.top().du;
        pq.pop();

        if (du > d[par][u]) continue;

        if (mini(d[!par][u], du + p)) pq.push({u, !par, d[!par][u]});
        for (auto &e : adj[par][u])
        {
            int v = e.F, w = e.S;
            if (mini(d[!par][v], du + w)) pq.push({v, !par, d[!par][v]});
        }
    }
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    cin >> n >> m >> p;
    FOR(i, 1, m)
    {
        int u, v, w;
        cin >> u >> v >> w;
        adj[0][u].push_back({v, w});
        adj[1][v].push_back({u, w});
    }

    Dijkstra();
    
    ll res = min(d[0][n], d[1][n]);
    if (res < oo) cout << res;
    else cout << -1;

    return 0;
}