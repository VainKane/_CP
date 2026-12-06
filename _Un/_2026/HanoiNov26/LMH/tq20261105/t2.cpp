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

int n;
vector<ii> adj[N];
ll dp[N][2];

void DFS(int u, int p)
{
    ll mx = -oo;
    for (auto &e : adj[u])
    {
        int v = e.F, w = e.S;
        if (v == p) continue;

        DFS(v, u);
        dp[u][0] += max(dp[v][0], dp[v][1]);
        maxi(mx, -max(dp[v][0], dp[v][1]) + dp[v][0] + w);
    }

    dp[u][1] = max(0LL, dp[u][0] + mx);
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    cin >> n;
    FOR(i, 2, n)
    {
        int u, v, w;
        cin >> u >> v >> w;
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    }

    DFS(1, -1);
    cout << max(dp[1][0], dp[1][1]);

    return 0;
}