#include <bits/stdc++.h>

using namespace std;

#define FOR(i, a, b) for (int i = (a), _b = (b); i <= _b; i++)
#define FORD(i, b, a) for (int i = (b), _a = (a); i >= _a; i--)
#define REP(i, n) for (int i = 0, _n = (n); i < _n; i++)
#define BIT(i, x) (((x) >> (i)) & 1)
#define MK(i) ((__int128)1 << (i))
#define all(v) v.begin(), v.end()
#define sz(v) ((int)v.size())
#define F first
#define S second
#define name ""

using ll = long long;
using ii = pair<int, int>;

template <class T> bool maxi(T &x, T const &y) { return x < y ? x = y, 1 : 0; }
template <class T> bool mini(T &x, T const &y) { return x > y ? x = y, 1 : 0; }

int const N = 100;

int n, m;
__int128 adj[N];

vector<ii> g[N][N];

int cy[N + 1], pos[N];
int c[N][N];

vector<ii> e;
bool visited[N][N];

inline int cnt(__int128 x) { return __builtin_popcountll((unsigned ll)x) + __builtin_popcountll(x >> 64); }
inline int ctz(__int128 x) { return (unsigned ll)x ? __builtin_ctzll(x) : 64 + __builtin_ctzll(x >> 64); }

bool Cycle(int pos, __int128 mask)
{
    if (pos == n) return BIT(0, adj[cy[n - 1]]);

    __int128 q = MK(cy[pos - 1]), vis = MK(cy[pos - 1]);
    __int128 s = mask | 1;

    while (q)
    {
        int i = ctz(q);
        q ^= MK(i);

        __int128 tmp = adj[i] & s & ~vis;
        q |= tmp, vis |= tmp;
    }

    if ((s & vis) != s) return false;

    s |= MK(cy[pos - 1]);
    for (__int128 tmp = mask; tmp; tmp ^= tmp & -tmp) if (cnt(adj[ctz(tmp)] & s) < 2) return false;

    vector<int> node(cnt(mask & adj[cy[pos - 1]]));

    int pt = 0;
    for (__int128 tmp = mask & adj[cy[pos - 1]]; tmp; tmp ^= tmp & -tmp) node[pt++] = ctz(tmp);
    sort(all(node), [&mask](int u, int v) { return cnt(adj[u] & mask) < cnt(adj[v] & mask); });

    for (auto &u : node) if (Cycle(pos + 1, mask ^ MK(cy[pos] = u))) return true;
    return false;
}

void DFS(int x, int y)
{
    visited[x][y] = true;
    c[x][y] ^= 3;
    for (auto &p : g[x][y]) if (!visited[p.F][p.S] && c[x][y] == c[p.F][p.S]) DFS(p.F, p.S);
}

bool Solve(bool tried = false)
{
    memset(visited, false, sizeof visited);
    for (auto &p : e) for (auto &q : g[p.F][p.S]) if (c[p.F][p.S] == c[q.F][q.S])
        return tried ? false : (DFS(q.F, q.S), Solve(true));

    return true;
}

void BFS(int xs, int ys)
{
    queue<ii> q;
    q.push({xs, ys});

    c[xs][ys] = 1;

    while (!q.empty())
    {
        int x = q.front().F, y = q.front().S;
        q.pop();

        for (auto &p : g[x][y]) if (!c[p.F][p.S])
        {
            c[p.F][p.S] = 3 ^ c[x][y];
            q.push(p);
        }
    }
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    int t; cin >> t;
    while (t--)
    {
        cin >> n >> m;
        memset(adj, 0, sizeof adj);
        FOR(i, 1, m)
        {
            int u, v;
            cin >> u >> v;

            u--, v--;
            adj[u] |= MK(v), adj[v] |= MK(u);
        }

        if (n >= 3 && m > 3 * n - 6)
        {
            cout << "NO\n";
            continue;
        }

        Cycle(1, (MK(n) - 1) ^ 1);
        REP(i, n) pos[cy[i]] = i;
        cy[n] = cy[0];

        FOR(i, 1, n)
        {
            adj[cy[i]] ^= MK(cy[i - 1]);
            adj[cy[i - 1]] ^= MK(cy[i]);
        }

        REP(i, n) REP(j, n) g[i][j].clear();
        e.clear();

        REP(i, n) for (__int128 tmp = adj[cy[i]]; tmp; tmp ^= tmp & -tmp)
        {
            int j = pos[ctz(tmp)];
            if (j < i) continue;

            e.push_back({i, j});
            FOR(x, i + 1, j - 1) for (__int128 haha = adj[cy[x]]; haha; haha ^= haha & -haha)
            {
                int y = pos[ctz(haha)];
                if (y < i || y > j)
                {
                    int u = min(x, y), v = max(x, y);
                    g[i][j].push_back({u, v});
                    g[u][v].push_back({i, j});
                }
            }
        }

        memset(c, 0, sizeof c);
        for (auto &p : e) if (!c[p.F][p.S]) BFS(p.F, p.S);
        cout << (Solve() ? "YES\n" : "NO\n");
    }

    return 0;
}