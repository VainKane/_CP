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

ll dp[N][31][31][2];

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
    }

    pw[0] = 1;
    FOR(i, 1, 30) pw[i] = pw[i - 1] << 1;

    BFS();

    memset(dp, -0x3f, sizeof dp);
    FOR(u, 1, n)
    {
        dp[u][0][0][0] = d[1];
        if (k) dp[u][1][0][1] = d[1];
    }

    FOR(i, 1, n)
    {
        int u = topo[i];
        FOR(j, 0, k) FOR(p, 0, min(n, 30)) REP(z, 2)
        {
            int ci = z ? t : c[i];
            REP(r, 2)
            {
                int ci1 = r ? t : c[i + 1];
                int b = ci == ci1 ? p + 1 : 0;

                maxi(dp[!cur][j + r][b][r], min((ll)oo, dp[cur][j][p][z] + ll(d[i + 1]) * pw[b]));
            }
        }
    }

    ll res = 0;
    FOR(j, 0, k) FOR(p, 0, min(n, 30)) REP(z, 2) maxi(res, dp[cur][j][p][z]);
    cout << (res <= 1e9 ? res : -1);

    return 0;
}
