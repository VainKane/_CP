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
#define name "IMPEVAL"

using ll = long long;
using ii = pair<int, int>;

template <class T> bool maxi(T &x, T const &y) { return x < y ? x = y, 1 : 0; }
template <class T> bool mini(T &x, T const &y) { return x > y ? x = y, 1 : 0; }

int const N = 1e5 + 5;

struct Edge
{
    int u, v, w;
    void Input() { cin >> u >> v >> w; }
    int Other(int p) { return p ^ u ^ v; }
};

int n, m, q;

Edge e[N];
vector<int> adj[N];

ll d1[N], d2[N];

void Dijsktra(int s, ll d[])
{
    memset(d, 0x3f, (n + 1) * sizeof (ll));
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

int Solve(int u)
{
    int cnt = 0;
    FOR(v, 1, n) cnt += d1[v] <= d1[u] && d2[v] <= d2[u];
    return cnt;
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    freopen(name".inp", "r", stdin);
    freopen(name".out", "w", stdout);

    cin >> n >> m >> q;
    FOR(i, 1, m)
    {
        e[i].Input();
        adj[e[i].u].push_back(i);
        adj[e[i].v].push_back(i);
    }

    while (q--)
    {
        int idx, val;
        cin >> idx >> val;

        int cur = e[idx].w;
        e[idx].w = val;

        Dijsktra(1, d1), Dijsktra(2, d2);
        e[idx].w = cur;

        cout << Solve(e[idx].u) << ' ' << Solve(e[idx].v) << '\n';
    }

    return 0;
}