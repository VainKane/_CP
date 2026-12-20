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

int pw[36];

namespace Sub1
{
    bool CheckSub() { return n <= 15; }

    int const N = 36;

    int deg[N], topo[N];
    ll dp[N][N];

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

    void Process()
    {
        FOR(u, 1, n) for (auto &v : adj[u]) deg[v]++;
        BFS();

        ll res = 0;
        REP(mask, MK(n)) if (__builtin_popcount(mask) <= k)
        {
            FOR(u, 1, n)
            {
                FOR(j, 1, 30) dp[u][j] = -5e18;
                dp[u][0] = d[u];
            }

            FOR(i, 1, n)
            {
                int u = topo[i], cu = BIT(u - 1, mask) ? t : c[u];
                FOR(j, 0, 30) for (auto &v : adj[u]) if (dp[u][j] >= 0)
                {
                    int cv = BIT(v - 1, mask) ? t : c[v];
                    int b = cu == cv ? j + 1 : 0;
                    maxi(dp[v][b], min((ll)oo, dp[u][j] + (ll)d[v] * pw[b]));
                }

                FOR(j, 0, 30) if (dp[u][j] >= 0)
                {
                    if (dp[u][j] > 1e9)
                    {
                        cout << -1;
                        return;
                    }

                    maxi(res, dp[u][j]);
                }
            }
        }

        cout << res;
    }
}

namespace Sub3
{
    bool CheckSub()
    {
        if (m != n - 1) return false;
        FOR(u, 1, n - 1) if (sz(adj[u]) != 1 || adj[u][0] != u + 1) return false;
        return true;
    }

    int const N = 309;

    ll dp[2][36][36][2];
    bool cur = 1;

    void Process()
    {
        memset(dp, -0x3f, sizeof dp);
        dp[!cur][0][0][0] = d[1];
        if (k) dp[!cur][1][0][1] = d[1];

        FOR(i, 1, n)
        {
            cur ^= 1;
            memset(dp[!cur], -0x3f, sizeof dp[!cur]);

            FOR(j, 0, min(k, 30)) FOR(p, 0, min(n, 30)) REP(z, 2)
            {
                int ci = z ? t : c[i];
                REP(r, 2)
                {
                    int ci1 = r ? t : c[i + 1];
                    int b = ci == ci1 ? p + 1 : 0;

                    maxi(dp[!cur][j + r][b][r], min((ll)oo, dp[cur][j][p][z] + ll(d[i + 1]) * pw[b]));
                }

                if (dp[cur][j][p][z] > 1e9)
                {
                    cout << -1;
                    return;
                }
            }
        }

        ll res = 0;
        FOR(j, 0, min(k, 30)) FOR(p, 0, min(n, 30)) REP(z, 2) maxi(res, dp[cur][j][p][z]);
        cout << (res <= 1e9 ? res : -1);
    }
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    freopen(name".inp", "r", stdin);
    freopen(name".ans", "w", stdout);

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

    if (Sub1::CheckSub()) return Sub1::Process(), 0;
    if (Sub3::CheckSub()) return Sub3::Process(), 0;
    cout << -1;

    return 0;
}