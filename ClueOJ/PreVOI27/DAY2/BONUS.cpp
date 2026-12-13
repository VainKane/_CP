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
int const LOG = 20;
ll const oo = 1e18 + 3;

vector<ii> adj[2][5 * N];

struct SegmentTree
{
    int n;
    bool t;

    void Add(int u, int v, int w)
    {
        if (!t) adj[t][u].push_back({v, w});
        else adj[t][v].push_back({u, w});
    }
    
    void Build(int v, int l, int r)
    {
        if (l == r)
        {
            Add(v + n, l, 0);
            return;
        }

        int mid = l + r >> 1;
        Build(v << 1, l, mid);
        Build(v << 1 | 1, mid + 1, r);

        Add(v + n, (v << 1) + n, 0);
        Add(v + n, (v << 1 | 1) + n, 0);
    }

    SegmentTree(int _n = 0, bool _t = 0)
    {
        n = _n, t = _t;
        if (n) Build(1, 1, n);
    }

    void Update(int v, int l, int r, int pos, int left, int right, int w)
    {
        if (l > right || r < left) return;
        if (left <= l && right >= r)
        {
            Add(pos, v + n, w);
            return;
        }

        int mid = l + r >> 1;
        Update(v << 1, l, mid, pos, left, right, w);
        Update(v << 1 | 1, mid + 1, r, pos, left, right, w);
    }

    void Update(int pos, int l, int r, int w) { Update(1, 1, n, pos, l, r, w); }
};

int n, k;
int c[N], p[N], a[N], b[N];

SegmentTree it[2];
ll d1[5 * N], dn[5 * N];

ll up[LOG][N];

void Dijkstra(int s, vector<ii> adj[], ll d[])
{
    memset(d, 0x3f, (5 * n + 1) * sizeof(ll));
    d[s] = 0;

    priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<pair<ll, int>>> pq;
    pq.push({d[s], s});

    while (!pq.empty())
    {
        int u = pq.top().S;
        ll du = pq.top().F;
        pq.pop();

        if (du > d[u]) continue;

        for (auto &e : adj[u])
        {
            int v = e.F, w = e.S;
            if (mini(d[v], du + w)) pq.push({d[v], v});
        }
    }
}

void Build()
{
    FOR(i, 1, n) up[0][i] = dn[i];
    FOR(j, 1, 31 - __builtin_clz(n)) FOR(i, 1, n - MK(j) + 1)
        up[j][i] = min(up[j - 1][i], up[j - 1][i + MK(j - 1)]);
}

ll Get(int l, int r)
{
    int k = 31 - __builtin_clz(r - l + 1);
    return min(up[k][l], up[k][r - MK(k) + 1]);
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    cin >> n >> k;

    REP(i, 2) it[i] = SegmentTree(n, i);
    FOR(i, 1, k)
    {
        cin >> c[i] >> p[i] >> a[i] >> b[i];
        REP(j, 2) it[j].Update(c[i], a[i], b[i], p[i]);
    }

    Dijkstra(1, adj[0], d1);
    Dijkstra(n, adj[1], dn);
    Build();

    FOR(i, 1, k)
    {
        ll res = min(d1[n], d1[c[i]] + Get(a[i], b[i]));
        cout << (res < oo ? res : -1) << '\n';
    }
    
    return 0;
}