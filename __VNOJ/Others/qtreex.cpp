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

int const N = 1e4 + 5;
int const oo = 1e9 + 9;

struct Edge
{
    int u, v, w;
    void Input() { cin >> u >> v >> w; }
    int Other(int p) { return p ^ u ^ v; }
};

Edge e[N];
int id[N];

struct SegmentTree
{
    vector<int> tMin, tMax, lz;
    int n;

    SegmentTree(int _n = 0)
    {
        n = _n;
        tMin = tMax = lz = vector<int>(4 * n, 0);
    }

    void Lazy(int v)
    {
        if (!lz[v]) return;
        FOR(u, v << 1, v << 1 | 1)
        {
            swap(tMin[u], tMax[u]), lz[u] ^= 1;
            tMin[u] *= -1, tMax[u] *= -1;
        }

        lz[v] = 0;
    }

    void PosUpdate(int v, int l, int r, int pos, int val)
    {
        if (l == r)
        {
            tMin[v] = tMax[v] = val;
            return;
        }

        Lazy(v);
        int mid = l + r >> 1;

        if (pos <= mid) PosUpdate(v << 1, l, mid, pos, val);
        else PosUpdate(v << 1 | 1, mid + 1, r, pos, val);

        tMin[v] = min(tMin[v << 1], tMin[v << 1 | 1]);
        tMax[v] = max(tMax[v << 1], tMax[v << 1 | 1]);
    }

    void RangeUpdate(int v, int l, int r, int left, int right)
    {
        if (l > right || r < left) return;
        if (left <= l && right >= r)
        {
            swap(tMin[v], tMax[v]);
            tMin[v] *= -1, tMax[v] *= -1;
            lz[v] ^= 1;
            return;
        }

        Lazy(v);
        int mid = l + r >> 1;

        RangeUpdate(v << 1, l, mid, left, right);
        RangeUpdate(v << 1 | 1, mid + 1, r, left, right);

        tMin[v] = min(tMin[v << 1], tMin[v << 1 | 1]);
        tMax[v] = max(tMax[v << 1], tMax[v << 1 | 1]);
    }

    int Get(int v, int l, int r, int left, int right)
    {
        if (l > right || r < left) return -oo;
        if (left <= l && right >= r) return tMax[v];

        Lazy(v);
        int mid = l + r >> 1;

        int m1 = Get(v << 1, l, mid, left, right);
        int m2 = Get(v << 1 | 1, mid + 1, r, left, right);

        return max(m1, m2);
    }

    void PosUpdate(int pos, int val)
    {
        if (pos < 1 || pos > n) return;
        PosUpdate(1, 1, n, pos, val);
    }

    void RangeUpdate(int l, int r)
    {
        if (l < 1 || r > n || l > r) return;
        RangeUpdate(1, 1, n, l, r);
    }

    int Get(int l, int r)
    {
        if (l > r) return -oo;
        return Get(1, 1, n, l, r);
    }
};

int n;
vector<int> adj[N];

int sz[N], bigChild[N];
int head[N], pos[N];
int timer = 0;

int par[N];

SegmentTree it;

void DFSPrepare(int u, int p)
{
    head[u] = u, bigChild[u] = 0;
    sz[u] = 1;
    int mx = 0;

    for (auto &i : adj[u])
    {
        int v = e[i].Other(u);
        if (v == p) continue;

        par[v] = u;
        DFSPrepare(v, u);
        if (maxi(mx, sz[v])) bigChild[u] = i;
        sz[u] += sz[v];
    }
}

void DFS(int u, int p)
{
    if (bigChild[u])
    {
        int v = e[bigChild[u]].Other(u);
        head[v] = head[u];
        id[bigChild[u]] = pos[v] = ++timer, DFS(v, u);
    }

    for (auto &i : adj[u]) if (i != bigChild[u])
    {
        int v = e[i].Other(u);
        if (v != p) id[i] = pos[v] = ++timer, DFS(v, u);
    }
}

int LCA(int u, int v)
{
    while (head[u] != head[v])
    {
        if (pos[u] > pos[v]) u = par[head[u]];
        else v = par[head[v]];
    }

    return pos[u] < pos[v] ? u : v;
}

void AncUpdate(int u, int p)
{
    while (head[u] != head[p])
    {
        it.RangeUpdate(pos[head[u]], pos[u]);
        u = par[head[u]];
    }

    it.RangeUpdate(pos[p] + 1, pos[u]);
}

void Update(int u, int v)
{
    int p = LCA(u, v);
    AncUpdate(u, p), AncUpdate(v, p);
}

int AncGet(int u, int p)
{
    int res = -oo;
    while (head[u] != head[p])
    {
        maxi(res, it.Get(pos[head[u]], pos[u]));
        u = par[head[u]];
    }

    return max(res, it.Get(pos[p] + 1, pos[u]));
}

int Get(int u, int v)
{
    int p = LCA(u, v);
    return max(AncGet(u, p), AncGet(v, p));
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    int t; cin >> t;
    while (t--)
    {
        cin >> n;

        FOR(u, 1, n) adj[u].clear();
        timer = 0;

        FOR(i, 1, n - 1)
        {
            e[i].Input();
            adj[e[i].u].push_back(i);
            adj[e[i].v].push_back(i);
        }

        DFSPrepare(1, -1);
        DFS(1, -1);

        it = SegmentTree(n - 1);
        FOR(i, 1, n - 1) it.PosUpdate(id[i], e[i].w);

        string type;
        int u, v;

        while (cin >> type)
        {
            if (type[0] == 'D') break;
            cin >> u >> v;

            if (type[0] == 'C') it.PosUpdate(id[u], v);
            else if (type[0] == 'N') Update(u, v);
            else cout << (u == v ? 0 : Get(u, v)) << '\n';
        }
    }

    return 0;
}