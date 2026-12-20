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
#define name "MGT"

using ll = long long;
using ii = pair<int, int>;

template <class T> bool maxi(T &x, T const &y) { return x < y ? x = y, 1 : 0; }
template <class T> bool mini(T &x, T const &y) { return x > y ? x = y, 1 : 0; }

int const N = 4e5 + 5;

int k, m, n;
vector<vector<int>> a;
vector<int> adj[N];

int deg[N], topo[N];
bool mark[N];

bool visited[N];
int res[N];

void BFS()
{
    queue<int> q;
    FOR(u, 1, k) if (!deg[u]) q.push(u);
    int pt = 0;

    while (!q.empty())
    {
        int u = q.front(); q.pop();
        topo[++pt] = u;
        mark[u] = true;
        for (auto &v : adj[u]) if (!--deg[v]) q.push(v);
    }
}

void DFS(int u)
{
    visited[u] = true;
    res[u]++;
    for (auto &v : adj[u]) if (!visited[v]) DFS(v);
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    freopen(name".inp", "r", stdin);
    freopen(name".out", "w", stdout);

    cin >> k >> m >> n;
    a.assign(m + 5, vector<int>(n + 5, 0));
    FOR(i, 1, m) FOR(j, 1, n) cin >> a[i][j];

    FOR(i, 2, m) FOR(j, 1, n)
    {
        int v = a[i][j], u = a[i - 1][j];
        if (u == v) continue;
        adj[u].push_back(v);
        deg[v]++;
    }

    FOR(i, 1, k)
    {
        sort(all(adj[i]));
        adj[i].erase(unique(all(adj[i])), adj[i].end());
    }

    BFS();
    FOR(u, 1, k) if (mark[u])
    {
        memset(visited, false, (k + 1) * sizeof(bool));
        visited[u] = true;
        DFS(u);
    }

    FOR(u, 1, k) cout << (mark[u] ? res[u] - 1 : -1) << ' ';

    return 0;
}
