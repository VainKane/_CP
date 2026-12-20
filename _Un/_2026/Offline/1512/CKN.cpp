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
#define name "CKN"

using ll = long long;
using ii = pair<int, int>;

template <class T> bool maxi(T &x, T const &y) { return x < y ? x = y, 1 : 0; }
template <class T> bool mini(T &x, T const &y) { return x > y ? x = y, 1 : 0; }

int const N = 1e4 + 5;
int const oo = 1e9 + 9;

int n, m, k, t;

int d[N], c[N];
vector<int> adj[N];

int dp[N][31][31][2];

int pw[31];
int deg[N], topo[N];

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
    
    freopen(name".inp", "r", stdin);
    freopen(name".out", "w", stdout);
    
    cin >> n >> m >> k >> t;
    FOR(i, 1, n) cin >> d[i] >> c[i];
    FOR(i, 1, m)
    {
        int u, v;
        cin >> u >> v;
        u++, v++;
        adj[u].push_back(v);
        deg[v]++;
    }

    pw[0] = 1;
    FOR(i, 1, 30) pw[i] = pw[i - 1] << 1;

    BFS();

    memset(dp, -1, sizeof dp);
    FOR(u, 1, n)
    {
        dp[u][0][0][0] = d[u];
        if (k) dp[u][1][0][1] = d[u];
    }

    int res = 0;
    FOR(i, 1, n)
    {
        int u = topo[i];
        FOR(j, 0, min(k, 30)) FOR(p, 0, min(n, 30)) REP(z, 2) if (dp[u][j][p][z] != -1)
        {
            int cu = z ? t : c[u];
            for (auto &v : adj[u]) REP(r, 2)
            {
                int cv = r ? t : c[v];
                int b = cu == cv ? p + 1 : 0;

                maxi(dp[v][j + r][b][r], (int)min((ll)oo, dp[u][j][p][z] + (ll)d[v] * pw[b]));
            }

            maxi(res, dp[u][j][p][z]);
            if (res > 1e9) return !(cout << -1);
        }
    }

    cout << res;

    return 0;
}