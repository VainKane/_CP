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

int const N = 509 * 509;
int const oo = 1e9 + 9;

int m, n;

vector<ii> adj[N];
int d[N];

int GetId(int i, int j) { return (i - 1) * (n + 1) + j; }

void BFS()
{
    deque<int> q;
    q.push_back(1);

    memset(d, 0x3f, sizeof d);
    d[1] = 0;

    while (!q.empty())
    {
        int u = q.front(); q.pop_front();
        for (auto &e : adj[u])
        {
            int v = e.F, w = e.S;
            if (mini(d[v], d[u] + w))
            {
                if (w) q.push_back(v);
                else q.push_front(v);
            }
        }
    }
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    cin >> m >> n;
    FOR(i, 1, m)
    {
        string s; cin >> s;
        FOR(j, 1, n)
        {
            int u = GetId(i, j), v = GetId(i + 1, j + 1);
            int w = s[j - 1] == '/';

            adj[u].push_back({v, w});
            adj[v].push_back({u, w});

            u = GetId(i + 1, j), v = GetId(i, j + 1);
            w ^= 1;

            adj[u].push_back({v, w});
            adj[v].push_back({u, w});
        }
    }

    BFS();

    int t = GetId(m + 1, n + 1);
    if (d[t] < oo) cout << d[t];
    else cout << "NO SOLUTION";

    return 0;
}