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

int const N = 2e5 + 5;
int const oo = 1e9 + 9;

int n, m;
vector<int> adj[N];

int d1[N], d2[N];
int d[N];

void BFS(int s, int d[])
{
    memset(d, 0x3f, (n + 1) * sizeof(int));
    d[s] = 0;

    queue<int> q;
    q.push(s);

    while (!q.empty())
    {
        int u = q.front(); q.pop();
        
        for (auto &v : adj[u]) if (d[v] > oo)
        {
            d[v] = d[u] + 1;
            q.push(v);
        }
    }
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    cin >> n >> m;
    FOR(i, 1, m)
    {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    BFS(1, d1), BFS(2, d2);

    FOR(u, 3, n)
    {
        BFS(u, d);

        ll res = oo;
        FOR(v, 1, n) mini(res, 1LL * d1[v] + d2[v] + d[v]);
        cout << (res == oo ? -1 : res) << ' ';
    }

    return 0;
}