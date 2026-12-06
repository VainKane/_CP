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

struct State
{
    int u, sk, du;
    bool operator < (State const other) const { return du > other.du; }
};

int n, m, q;

ii adj[N][N];
int pt[N];

int d[2][N];

void Dijkstra()
{
    memset(d, 0x3f, sizeof d);
    d[0][1] = 0;

    priority_queue<State> pq;
    pq.push({1, 0, d[0][1]});

    while (!pq.empty())
    {
        int u = pq.top().u, sk = pq.top().sk, du = pq.top().du;
        pq.pop();

        if (du > d[sk][u]) continue;

        REP(i, pt[u])
        {
            int v = adj[u][i].F, w = adj[u][i].S;
            if (mini(d[sk][v], du + w)) pq.push({v, sk, d[sk][v]});
            if (!sk && mini(d[1][v], du)) pq.push({v, 1, d[1][v]});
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
    }

    Dijkstra();

    while (q--)
    {
        int s, t;
        cin >> s >> t;
        cout << min(d[0][s], d[1][s] + t) << '\n';
    }

    return 0;
}