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
#define name "BAI2"

using ll = long long;
using ii = pair<int, int>;

template <class T> bool maxi(T &x, T const &y) { return x < y ? x = y, 1 : 0; }
template <class T> bool mini(T &x, T const &y) { return x > y ? x = y, 1 : 0; }

int const N = 2e5 + 5;

int n, m;
int a[2 * N];
vector<int> adj[N];

int in[N], out[N];
int timer = 0;

void DFS(int u, int p)
{
    in[u] = ++timer;
    for (auto &v : adj[u]) if (v != p) DFS(v, u);
    out[u] = timer;
}

bool Child(int u, int v) { return in[u] <= in[v] && out[v] <= out[u]; }

bool Check()
{
    FOR(i, 1, m) FOR(j, i + 1, m) if (Child(a[j], a[i])) return false;
    return true;
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    freopen(name".inp", "r", stdin);
    freopen(name".out", "w", stdout);

    cin >> n >> m;
    FOR(i, 2, n)
    {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    
    FOR(i, 1, m) cin >> a[i];

    FOR(u, 1, n)
    {
        timer = 0;
        DFS(u, -1);
        cout << Check();
    }

    return 0;
}