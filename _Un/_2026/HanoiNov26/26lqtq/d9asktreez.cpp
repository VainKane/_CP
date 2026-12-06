#include <bits/stdc++.h>

#ifndef LOCALONLY
#include "asktreelib.h"
#endif // LOCALONLY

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

int const N = 5009;

#ifdef LOCALONLY

void SOLVE(int n);

namespace Jury
{
    int const LOG = 20;
    
    int n;
    vector<int> adj[N];
    
    int up[LOG][2 * N];
    int pos[N], h[N];
    int timer = 0;
    
    bool cmp(int u, int v) { return pos[u] < pos[v]; }
    
    void DFS(int u, int p)
    {
        up[0][++timer] = u;
        pos[u] = timer;
    
        for (auto &v : adj[u]) if (v != p)
        {
            h[v] = h[u] + 1;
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

    int Dist(int u, int v) { return assert(LCA(u, v)), h[u] + h[v] - 2 * h[LCA(u, v)]; }
    
    void Init()
    {
        cin >> n;
        FOR(i, 2, n)
        {
            int u, v;
            cin >> u >> v;
            adj[u].push_back(v);
            adj[v].push_back(u);
        }
        
        DFS(1, -1);
        Build();
    }

    int ASK(vector<int> s)
    {
        assert(sz(s) >= 2);
        for (auto &u : s) assert(1 <= u && u <= n);

        sort(all(s), cmp);
        s.push_back(s[0]);
    
        ll res = 0;
        REP(i, sz(s) - 1) res += Dist(s[i], s[i + 1]);
        return res / 2;
    }

    void ANSWER(int u, int v) { cout << u << ' ' << v << '\n'; }
    void Judge() { SOLVE(n); }
}

int ASK(vector<int> s) { return Jury::ASK(s); }
void ANSWER(int u, int v) { Jury::ANSWER(u, v); }

#endif // LOCALONLY

int n;

int h[N], pre[N];
vector<int> id[N];

vector<int> nodes[N];
int par[N];

namespace Sub2
{
    bool CheckSub() { return n > 1000; }
    void Process()
    {
        ii mx = {0, 0};
        FOR(i, 2, n) maxi(mx, {ASK({1, i}), i});

        vector<ii> tour;
        FOR(i, 1, n) if (i != mx.S) tour.push_back({ASK({mx.S, i}), i});
    
        sort(all(tour));

        ANSWER(mx.S, tour[0].S);
        FOR(i, 1, sz(tour) - 1) ANSWER(tour[i].S, tour[i - 1].S);
    }
}

void SOLVE(int _n)
{
    n = _n;

    if (Sub2::CheckSub()) return Sub2::Process();

    FOR(u, 2, n) h[u] = ASK({1, u}), id[h[u]].push_back(u);
    id[0] = {1};

    pre[0] = 1;
    FOR(i, 1, n) pre[i] = pre[i - 1] + sz(id[i]);
    vector<int> v;

    FOR(i, 1, n - 1)
    {
        if (i >= 2) v.insert(v.end(), all(id[i - 2]));

        REP(j, sz(id[i - 1]))
        {
            nodes[j] = j ? nodes[j - 1] : v;
            nodes[j].push_back(id[i - 1][j]);
        }

        for (auto &u : id[i])
        {
            int l = 0, r = sz(id[i - 1]) - 1;
            while (l <= r)
            {
                int mid = l + r >> 1;
    
                nodes[mid].push_back(u);

                if (ASK(nodes[mid]) == (h[u] >= 2 ? pre[h[u] - 2] : 0) + mid + 1) par[u] = id[h[u] - 1][mid], r = mid - 1;
                else l = mid + 1;
    
                nodes[mid].pop_back();
            }
        }
    }

    FOR(u, 2, n) ANSWER(u, par[u]);
}

#ifdef LOCALONLY
int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    Jury::Init();
    Jury::Judge();

    return 0;
}
#endif // LOCALONLY