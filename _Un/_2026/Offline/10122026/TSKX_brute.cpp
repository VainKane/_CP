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
#define name "TSKX"

using ll = long long;
using ii = pair<int, int>;

template <class T> bool maxi(T &x, T const &y) { return x < y ? x = y, 1 : 0; }
template <class T> bool mini(T &x, T const &y) { return x > y ? x = y, 1 : 0; }

int const N = 2e5 + 5;

int n;
vector<int> adj[N];

namespace Sub1
{
    bool CheckSub()
    {
        FOR(u, 2, n) if (sz(adj[u]) > 1 || adj[u][0] != 1) return false;
        return true;
    }

    void Process() { cout << n - 1; }
}

namespace Sub2
{
    bool CheckSub()
    {
        if (n < 8) return false;
        FOR(u, 1, n) if (sz(adj[u]) > 2) return false;
        return true;
    }

    void Process() { cout << ((n & 1) ? 4 : 3); }
}

namespace Sub4
{
    bool CheckSub() { return true; }

    int s = 1;

    int f[N], g[N];
    int fPar[N];

    int id[N];

    vector<int> nodes;

    void DFSPrepare(int u, int p)
    {
        f[u] = g[u] = fPar[u] = 0;
        nodes.push_back(u);

        for (auto &v : adj[u]) if (v != p && v != s)
        {
            DFSPrepare(v, u);
            int x = f[v] + 1;
            if (x > f[u]) g[u] = f[u], f[u] = x;
            else maxi(g[u], x);
        }
    }

    void DFS(int u, int p)
    {
        for (auto &v : adj[u]) if (v != p && v != s)
        {
            int mx = f[u] == f[v] + 1 ? g[u] : f[u];
            fPar[v] = max(mx, fPar[u]) + 1;
            DFS(v, u);
        }
    }

    void Process()
    {
        FOR(i, 1, n) id[i] = i;
        sort(id + 1, id + n + 1, [](int u, int v) { return sz(adj[u]) > sz(adj[v]); });

        int res = 0;
        FOR(i, 1, n)
        {
            s = id[i];
            if (sz(adj[s]) * 2 <= res) break;

            int cost = 0;
            for (auto &u : adj[s])
            {
                nodes.clear();
                DFSPrepare(u, -1);
                DFS(u, -1);

                int cnt = 0, mn = n + 1;
                for (auto &v : nodes)
                {
                    if (mini(mn, max(f[v], fPar[v]))) cnt = 1;
                    else if (mn == max(f[v], fPar[v])) cnt++;
                }

                cost += cnt;
            }

            maxi(res, cost);
        }

        cout << res;
    }
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    freopen(name".inp", "r", stdin);
    freopen(name".ans", "w", stdout);

    cin >> n;
    FOR(i, 2, n)
    {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    if (Sub1::CheckSub()) return Sub1::Process(), 0;
    if (Sub2::CheckSub()) return Sub2::Process(), 0;
    if (Sub4::CheckSub()) return Sub4::Process(), 0;

    return 0;
}
