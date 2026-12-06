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

int n, m, k, q;
vector<ii> adj[N];

int topo[N], par[N];
pair<ll, int> dp[N][2];

pair<ll, int> Add(pair<ll, int> a, pair<ll, int> b) { return {a.F + b.F, a.S + b.S}; }

void DFS(int u, int p)
{
    for (auto &e : adj[u])
    {
        int v = e.F;
        if (v != p) par[v] = u, DFS(v, u);
    }

    topo[++m] = u;
}

pair<ll, int> Get(ll c)
{
    FOR(i, 1, n) REP(j, 2) dp[i][j] = {0, 0};
    FOR(i, 1, n)
    {
        int u = topo[i];
        pair<ll, int> mx = {-oo, 0};

        for (auto &e : adj[u])
        {
            int v = e.F, w = e.S;
            if (v == par[u]) continue;

            auto haha = max(dp[v][0], dp[v][1]);

            dp[u][0] = Add(dp[u][0], haha);
            maxi(mx, {-haha.F + dp[v][0].F + w - c, -haha.S + dp[v][0].S - 1});
        }

        dp[u][1] = max({0LL, 0}, Add(dp[u][0], mx));
    }

    return max(dp[1][0], dp[1][1]);
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    cin >> n >> q;
    FOR(i, 2, n)
    {
        int u, v, w;
        cin >> u >> v >> w;
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    }

    DFS(1, -1);

    while (q--)
    {
        cin >> k;

        ll l = -1e9, r = 1e9;
        ll res = 0;

        while (l <= r)
        {
            ll mid = l + r >> 1;
            auto val = Get(mid);

            if (-val.S <= k) res = val.F + k * mid, r = mid - 1;
            else l = mid + 1;
        }

        cout << max(0LL, res) << '\n';
    }

    return 0;
}