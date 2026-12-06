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
#define name "PINE"

using ll = long long;
using ii = pair<int, int>;

template <class T> bool maxi(T &x, T const &y) { return x < y ? x = y, 1 : 0; }
template <class T> bool mini(T &x, T const &y) { return x > y ? x = y, 1 : 0; }

int const N = 2e5 + 5;

int n, q;

int a[N];
vector<int> adj[N];

namespace Sub1
{
    bool CheckSub() { return n <= 5000 && q <= 5000; }
    
    int const LOG = 20;

    int up[LOG][2 * N];
    int pos[N], par[N];
    int timer = 0;
    
    bool cmp(int u, int v) { return pos[u] < pos[v]; }
    
    void DFS(int u, int p)
    {
        up[0][++timer] = u;
        pos[u] = timer;
    
        for (auto &v : adj[u]) if (v != p)
        {
            par[v] = u;
            DFS(v, u);
            up[0][++timer] = u;
        }
    }
    
    void Build()
    {
        FOR(j, 1, 31 - __builtin_clz(timer)) FOR(i, 1, timer - MK(j) + 1)
            up[j][i] = min(up[j - 1][i], up[j - 1][i + MK(j - 1)], cmp);
    }
    
    int LCA(int u, int v)
    {
        u = pos[u], v = pos[v];
        if (u > v) swap(u, v);
    
        int k = 31 - __builtin_clz(v - u + 1);
        return min(up[k][u], up[k][v - MK(k) + 1], cmp);
    }
    
    void Update(int u, int p, int w) { while (u != p) a[u] %= w, u = par[u]; }
    
    void Process()
    {
        DFS(1, -1);
        Build();

        FOR(i, 1, q)
        {
            int u, v, w;
            cin >> u >> v >> w;

            int p = LCA(u, v);

            Update(u, p, w), Update(v, p, w);
            a[p] %= w;

            ll res = 0;
            FOR(u, 1, n) res += a[u] % i;
            cout << res << '\n';
        }
    }
}

namespace Sub2
{
    bool CheckSub()
    {
        FOR(u, 1, n)
        {
            if (sz(adj[u]) > 2) return false;
            for (auto &v : adj[u]) if (abs(u - v) > 1) return false;
        }

        return true;
    }

    set<int> pos[3];

    void Update(int l, int r, int w)
    {
        if (w > 2) return;
        FOR(x, w, 2)
        {
            auto it = pos[x].lower_bound(l);
            while (it != pos[x].end() && *it <= r)
            {
                a[*it] = 0;
                pos[x].erase(it);
                it = pos[x].lower_bound(l);
            }
        }
    }

    void Process()
    {
        FOR(i, 1, n) if (a[i]) pos[a[i]].insert(i);
        FOR(t, 1, q)
        {
            int u, v, w;
            cin >> u >> v >> w;
            if (u > v) swap(u, v);

            Update(u, v, w);

            ll res = 0;
            FOR(i, 1, 2) res += (i % t) * sz(pos[i]);
            cout << res << '\n';
        }
    }
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);
    
    freopen(name".inp", "r", stdin);
    freopen(name".out", "w", stdout);
    
    cin >> n >> q;
    FOR(i, 1, n) cin >> a[i];
    FOR(i, 2, n)
    {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    if (Sub1::CheckSub()) return Sub1::Process(), 0;
    if (Sub2::CheckSub()) return Sub2::Process(), 0;

    return 0;
}