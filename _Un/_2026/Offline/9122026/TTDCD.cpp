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
#define name "TTDCD"

using ll = long long;
using ii = pair<int, int>;

template <class T> bool maxi(T &x, T const &y) { return x < y ? x = y, 1 : 0; }
template <class T> bool mini(T &x, T const &y) { return x > y ? x = y, 1 : 0; }

int const N = 1e5 + 5;

int n;
vector<int> adj[N];

namespace Sub1
{
    bool CheckSub() { return n <= 5000; }

    int in[N];
    int timer = 0;

    void DFS(int u, int p)
    {
        in[u] = ++timer;
        for (auto &v : adj[u]) if (v != p) DFS(v, u);
    }

    void Process()
    {
        FOR(u, 1, n)
        {
            timer = 0, DFS(u, -1);
            int res = 0;
            FOR(u, 1, n) res += in[u] == u;
            cout << res << ' ';
        }
    }
}

namespace Sub2
{
    bool CheckSub()
    {
        FOR(u, 1, n) if (sz(adj[u]) > 2) return false;
        return true;
    }

    int pos[N], node[N];
    int timer = 0;

    bool dir[N];
    int res[N];

    void DFS(int u, int p)
    {
        pos[u] = ++timer;
        node[timer] = u;
        for (auto &v : adj[u]) if (v != p) DFS(v, u);
    }

    void Process()
    {
        FOR(u, 1, n) if (sz(adj[u]) == 1)
        {
            DFS(u, -1);
            break;
        }

        FOR(u, 1, n)
        {
            if (sz(adj[u]) == 1) dir[u] = pos[u] == 1;
            else dir[u] = pos[adj[u][0]] > pos[adj[u][1]];
        }

        res[1] = 1;
        FOR(i, 1, n) if (node[i] != 1)
        {
            int u = node[i], v;
            int l = i - u + 1, r = i + u - 1;

            if (l >= 1)
            {
                v = node[l];
                res[v] += dir[v] == 1;

                if (l == 1) FOR(j, 2, i - 1) res[node[j]] += dir[node[j]] == 0;
            }

            if (r <= n)
            {
               v = node[r];
               res[v] += dir[v] == 0;
               if (r == n) FOR(j, i + 1, n - 1) res[node[j]] += dir[node[j]] == 1;
            }

        }

        FOR(u, 1, n) cout << res[u] << ' ';
    }
}

namespace Sub3
{
    int cen = 0;
    bool CheckSub()
    {
        FOR(u, 1, n) if (sz(adj[u]) > 1)
        {
            if (cen) return false;
            cen = u;
        }

        return true;
    }

    int pos[N], node[N];
    int timer = 0;

    int pre[N], suf[N];
    int res[N];

    void DFS(int u, int p)
    {
        pos[u] = ++timer;
        node[timer] = u;
        for (auto &v : adj[u]) if (v != p) DFS(v, u);
    }

    void Process()
    {
        DFS(cen, -1);
        int res1 = 0;

        FOR(i, 1, n)
        {
            int u = node[i];
            pre[i] = pre[i - 1] + (i + 1 == u);
        }

        FORD(i, n, 1)
        {
            int u = node[i];
            suf[i] = suf[i + 1] + (i == u);
        }

        res[cen] = suf[1];
        FOR(i, 1, n) if (node[i] != cen)
        {
            int u = node[i];
            res[u] = pre[i - 1] + (u == 1) + suf[i + 1];
        }

        FOR(u, 1, n) cout << res[u] << ' ';
    }
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    freopen(name".inp", "r", stdin);
    freopen(name".out", "w", stdout);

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
    if (Sub3::CheckSub()) return Sub3::Process(), 0;

    return 0;
}
