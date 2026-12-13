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

int const N = 9e5 + 5;
ll const oo = 1e18 + 9;

vector<ii> adj[N];

struct SegmentTree
{
    int n;
    bool type;
    int os;

    SegmentTree(int _n = 0, bool _type = 0) { n = _n, type = _type, os = type ? n : 5 * n; }

    void Build(int v, int l, int r)
    {
        if (l == r)
        {
            if (type == 0) adj[v + os].push_back({l, 0});
            else adj[l].push_back({v + os, 0});
            return;
        }

        int mid = l + r >> 1;
        Build(v << 1, l, mid);
        Build(v << 1 | 1, mid + 1, r);

        if (type == 0)
        {
            adj[v + os].push_back({(v << 1) + os, 0});
            adj[v + os].push_back({(v << 1 | 1) + os, 0});
        }
        else
        {
            adj[(v << 1) + os].push_back({v + os, 0});
            adj[(v << 1 | 1) + os].push_back({v + os, 0});
        }
    }

    void Update(int v, int l, int r, int pos, int left, int right, int w)
    {
        if (l > right || r < left) return;
        if (left <= l && right >= r)
        {
            if (type == 0) adj[pos].push_back({v + os, w});
            else adj[v + os].push_back({pos, w});
            return;
        }

        int mid = l + r >> 1;
        Update(v << 1, l, mid, pos, left, right, w);
        Update(v << 1 | 1, mid + 1, r, pos, left, right, w);
    }

    void Update(int pos, int l, int r, int w) { Update(1, 1, n, pos, l, r, w); }
};

int n, q, s;
SegmentTree it[2];

ll d[N];

void Dijkstra()
{
    memset(d, 0x3f, sizeof d);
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

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    cin >> n >> q >> s;

    REP(i, 2)
    {
        it[i] = SegmentTree(n, i);
        it[i].Build(1, 1, n);
    }

    while (q--)
    {
        int t, v, l, r, w;
        
        cin >> t;
        if (t == 1)
        {
            cin >> l >> r >> w;
            adj[l].push_back({r, w});
        }
        else
        {
            cin >> v >> l >> r >> w;
            it[t - 2].Update(v, l, r, w);
        }
    }

    Dijkstra();
    FOR(u, 1, n) cout << (d[u] < oo ? d[u] : -1) << ' ';

    return 0;
}