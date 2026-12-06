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

int n, m, s;
vector<int> adj[N];
int dagAdj[N][6];

int topo[N], pos[N];
int pt = 0;

int deg[N];

void BFS()
{
    queue<int> q;
    FOR(u, 1, n) if (deg[u] <= 5) q.push(u);

    while (!q.empty())
    {
        int u = q.front(); q.pop();
        topo[++pt] = u, pos[u] = pt;
        for (auto &v : adj[u]) if (--deg[v] == 5) q.push(v);
    }
}

int Solve()
{
    int res = 0;
    FORD(i, n, 1)
    {
        int u = topo[i];
        FOR(j, 1, dagAdj[u][0]) FOR(k, j + 1, dagAdj[u][0])
        {
            int p = dagAdj[u][j], q = dagAdj[u][k];
            if (binary_search(all(adj[p]), q))
            {
                res += s == 3;
                if (s == 4) FOR(r, k + 1, dagAdj[u][0])
                {
                    int z = dagAdj[u][r];
                    res += binary_search(all(adj[z]), p) && binary_search(all(adj[z]), q);
                }
            }
        }
    }

    return res;
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    cin >> n >> m >> s;

    if (s >= 5) return !(cout << 0);
    if (s == 1) return !(cout << n);
    if (s == 2) return !(cout << m);

    FOR(i, 1, m)
    {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
        deg[u]++, deg[v]++;
    }

    FOR(u, 1, n) sort(all(adj[u]));
    BFS();

    FORD(i, n, 1)
    {
        int u = topo[i];
        for (auto &v : adj[u]) if (pos[u] < pos[v]) dagAdj[u][++dagAdj[u][0]] = v;
    }

    cout << Solve();

    return 0;
}