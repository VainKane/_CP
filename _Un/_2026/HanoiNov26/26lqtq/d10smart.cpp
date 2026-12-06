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

int const N = 5e5 + 5;

int n, m, q, k;

unsigned int seed;
unsigned int next_rand()
{
    seed ^= seed << 13;
    seed ^= seed >> 17;
    seed ^= seed << 5;
    return seed;
}

int a[N];
vector<int> adj[N];
int dagAdj[N][6];
int z[N];

int deg[N];

int pos[N];
int pt = 0;

ll sum[N];

void BFS()
{
    queue<int> q;
    FOR(u, 1, n) if (deg[u] <= 5) q.push(u);

    while (!q.empty())
    {
        int u = q.front(); q.pop();
        pos[u] = ++pt;
        for (auto &v : adj[u]) if (--deg[v] == 5) q.push(v);
    }
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    cin >> n >> m >> q >> k >> seed;
    FOR(i, 1, n) cin >> a[i];
    FOR(i, 1, m)
    {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
        deg[u]++, deg[v]++;
    }

    BFS();

    FOR(u, 1, n) for (auto &v : adj[u]) if (pos[u] < pos[v])
        dagAdj[u][++dagAdj[u][0]] = v, sum[v] += a[u];

    ll res = 0;
    FOR(i, 1, q)
    {
        int type = next_rand() % 2 + 1;
        int u = next_rand() % k + 1;

        if (type == 1)
        {
            int x = next_rand() % 1000000000 + 1;
            FOR(j, 1, dagAdj[u][0]) sum[dagAdj[u][j]] += x - a[u];
            a[u] = x;
        }
        else
        {
            ll s = sum[u];
            FOR(j, 1, dagAdj[u][0]) s += a[dagAdj[u][j]];
            res ^= s;
        }
    }

    cout << res;

    return 0;
}