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

int const N = 109;
int const oo = 1e9 + 9;

int n, m, k;

vector<ii> adj[N];

int d[MK(10)][N];
int f[MK(10)];

vector<int> sMask;
bool mark[MK(10)];

void Init()
{
    REP(mask, MK(2 * k)) if (__builtin_popcount(mask >> k) == __builtin_popcount(mask & (MK(k) - 1)))
    {
        sMask.push_back(mask);
        mark[mask] = true;
    }
}

void Cal()
{
    memset(d, 0x3f, sizeof d);
    FOR(u, 1, n)
    {
        d[0][u] = 0;
        if (u <= k) d[MK(u - 1)][u] = 0;
        if (u >= n - k + 1) d[MK(u - n + 2 * k - 1)][u] = 0;
    }

    REP(mask, MK(2 * k))
    {
        FOR(u, 1, n) for (int s = mask; s; s = (s - 1) & mask) mini(d[mask][u], d[mask ^ s][u] + d[s][u]);

        priority_queue<ii, vector<ii>, greater<ii>> pq;
        FOR(u, 1, n) if (d[mask][u] < oo) pq.push({d[mask][u], u});

        while (!pq.empty())
        {
            int u = pq.top().S, du = pq.top().F;
            pq.pop();

            if (du > d[mask][u]) continue;

            for (auto &e : adj[u])
            {
                int v = e.F, w = e.S;
                if (mini(d[mask][v], d[mask][u] + w)) pq.push({d[mask][v], v});
            }
        }
    }
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    cin >> n >> m >> k;
    FOR(i, 1, m)
    {
        int u, v, w;
        cin >> u >> v >> w;
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    }

    Init();
    Cal();

    memset(f, 0x3f, sizeof f);
    for (auto &mask : sMask)
    {
        FOR(u, 1, n) mini(f[mask], d[mask][u]);
        for (int s = mask; s; s = (s - 1) & mask) if (mark[s]) mini(f[mask], f[mask ^ s] + f[s]);
    }

    if (f[MK(2 * k) - 1] < oo) cout << f[MK(2 * k) - 1];
    else cout << "No solution";

    return 0;
}