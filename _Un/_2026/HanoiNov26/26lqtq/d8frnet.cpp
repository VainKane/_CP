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

int n;

vector<int> adj[N];
ii edges[N];

int cl[N];

void DFS(int u, int p, int c)
{
    int cur = 0;
    for (auto &id : adj[u])
    {
        int v = edges[id].F ^ edges[id].S ^ u;
        if (v == p) continue;

        cur += 1 + (cur + 1 == c);
        cl[id] = cur;
        DFS(v, u, cur);
    }
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    cin >> n;
    FOR(i, 2, n)
    {
        int u, v;
        cin >> u >> v;

        adj[u].push_back(i);
        adj[v].push_back(i);
        edges[i] = {u, v};
    }

    DFS(1, -1, 0);

    cout << *max_element(cl + 2, cl + n + 1) << '\n';
    FOR(i, 2, n) cout << cl[i] << '\n';

    return 0;
}