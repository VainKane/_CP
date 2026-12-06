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
#define name "NETW"

using ll = long long;
using ii = pair<int, int>;

template <class T> bool maxi(T &x, T const &y) { return x < y ? x = y, 1 : 0; }
template <class T> bool mini(T &x, T const &y) { return x > y ? x = y, 1 : 0; }

int const N = 1e5 + 5;
int const MOD = 998244353;
int const oo = 1e9 + 9;

int pw[N];

int PowMod(int a, int b)
{
    int res = 1;

    while (b)
    {
        if (b & 1) res = 1LL * res * a % MOD;
        a = 1LL * a * a % MOD;
        b >>= 1;
    }

    return res;
}

void Add(int &x, int const &y)
{
    x += y;
    if (x >= MOD) x -= MOD;
}

int n;
vector<ii> adj[N];

struct SegmentTree
{
    vector<int> t1, t2, sz, lz1, lz2;
    vector<int> t, lz;
    int n;

    void Build(int v, int l, int r)
    {
        sz[v] = r - l + 1;
        if (l == r) return;

        int mid = l + r >> 1;
        Build(v << 1, l, mid);
        Build(v << 1 | 1, mid + 1, r);
    }

    SegmentTree(int _n = 0)
    {
        n = _n;
        t1 = t2 = sz = lz1 = lz2 = vector<int>(4 * n, 0);
        t = lz = vector<int>(4 * n, 1);
        if (n) Build(1, 1, n);
    }

    void Lazy(int v)
    {
        if (lz2[v])
        {
            FOR(u, v << 1, v << 1 | 1)
            {
                t2[u] = (t2[u] + 1LL * pw[lz2[v]] * t1[u] + 1LL * lz2[v] * sz[u]) % MOD;
                lz2[u] += lz2[v];
            }

            lz2[v] = 0;
        }

        if (lz1[v])
        {
            FOR(u, v << 1, v << 1 | 1)
            {
                t1[u] = (t1[u] + 1LL * lz1[v] * sz[u]) % MOD;
                lz1[u] += lz1[v];
            }

            lz1[v] = 0;
        }

        if (lz[v] != 1)
        {
            FOR(u, v << 1, v << 1 | 1)
            {
                t[u] = 1LL * t[u] * PowMod(lz[v], sz[u]) % MOD;
                lz[u] = 1LL * lz[u] * lz[v] % MOD;
            }

            lz[v] = 1;
        }
    }

    void UpdateDist(int v, int l, int r, int left, int right, int type)
    {
        if (l > right || r < left) return;
        if (left <= l && right >= r)
        {
            if (type == 1) Add(t1[v], sz[v]), lz1[v]++;
            else t2[v] = (t2[v] + 2LL * t1[v] + sz[v]) % MOD, lz2[v]++;
            return;
        }

        Lazy(v);
        int mid = l + r >> 1;

        UpdateDist(v << 1, l, mid, left, right, type);
        UpdateDist(v << 1 | 1, mid + 1, r, left, right, type);

        t1[v] = (t1[v << 1] + t1[v << 1 | 1]) % MOD;
        t2[v] = (t2[v << 1] + t2[v << 1 | 1]) % MOD;
    }

    void UpdateDelta(int v, int l, int r, int left, int right, int delta)
    {
        if (l > right || r < left) return;
        if (left <= l && right >= r)
        {
            t[v] = 1LL * t[v] * PowMod(delta, sz[v]) % MOD;
            lz[v] = 1LL * lz[v] * delta % MOD;
            return;
        }

        Lazy(v);
        int mid = l + r >> 1;

        UpdateDelta(v << 1, l, mid, left, right, delta);
        UpdateDelta(v << 1 | 1, mid + 1, r, left, right, delta);

        t[v] = 1LL * t[v << 1] * t[v << 1 | 1] % MOD;
    }

    int Get(int v, int l, int r, int left, int right)
    {
        if (l > right || r < left) return 0;
        if (left <= l && right >= r) return 1LL * t2[v] * t[v] % MOD;

        Lazy(v);
        int mid = l + r >> 1;

        int val1 = Get(v << 1, l, mid, left, right);
        int val2 = Get(v << 1 | 1, mid + 1, r, left, right);

        return (val1 + val2) % MOD;
    }

    void UpdateDist(int l, int r, int type)
    {
        if (l < 1 || r > n || l > r) return;
        UpdateDist(1, 1, n, l, r, type);
    }

    void UpdateDelta(int l, int r, int delta)
    {
        if (l < 1 || r > n || l > r) return;
        UpdateDelta(1, 1, n, l, r, delta);
    }

    int Get(int l, int r)
    {
        if (l < 1 || r > n || l > r) return 0;
        return Get(1, 1, n, l, r);
    }
};

namespace Sub1
{
    bool CheckSub() { return n <= 5000; }

    int c[N], d[N];

    void DFS(int u, int p)
    {
        for (auto &e : adj[u])
        {
            int v = e.F, w = e.S;
            if (v == p) continue;

            c[v] = min(c[u], w);
            d[v] = d[u] + 1;
            DFS(v, u);
        }
    }

    void Process()
    {
        FOR(u, 1, n)
        {
            c[u] = oo, d[u] = 0;
            DFS(u, -1);

            int res = 0;
            FOR(i, 1, n) res = (res + 1LL * c[i] * d[i] % MOD * d[i]) % MOD;
            cout << res << '\n';
        }
    }
}

namespace Sub3
{
    bool CheckSub()
    {
        FOR(u, 1, n) for (auto &e : adj[u]) if (e.S != 1) return false;
        return true;
    }

    int sz[N];
    int f[N], fPar[N];
    int g[N], gPar[N];

    void DFSPrepare(int u, int p)
    {
        sz[u] = 1;
        for (auto &e : adj[u])
        {
            int v = e.F;
            if (v == p) continue;
            
            DFSPrepare(v, u);
            sz[u] += sz[v];
            f[u] = (f[u] + f[v] + sz[v]) % MOD;
            g[u] = (g[u] + g[v] + 2LL * f[v] + sz[v]) % MOD;
        }
    }

    void DFS(int u, int p)
    {
        for (auto &e : adj[u])
        {
            int v = e.F;
            if (v == p) continue;

            int x = (f[u] + fPar[u] - f[v] - sz[v]) % MOD;
            if (x < MOD) x += MOD;

            fPar[v] = (x + n - sz[v]) % MOD;
            if (fPar[v] < 0) fPar[v] += MOD;

            gPar[v] = ((ll)g[u] + gPar[u] - g[v] - 2 * f[v] - sz[v] + 2 * x + n - sz[v]) % MOD;
            if (gPar[v] < 0) gPar[v] += MOD;

            DFS(v, u);
        }
    }

    void Process()
    {
        DFSPrepare(1, -1);
        DFS(1, -1);
        FOR(u, 1, n) cout << g[u] + gPar[u] << '\n';
    }
}

namespace Sub5
{
    bool CheckSub()
    {
        FOR(u, 1, n) for (auto &e : adj[u]) if (abs(u - e.F) != 1) return false;
        return true;
    }

    SegmentTree it;
    int res[N];
    int w[N];

    void Process()
    {
        pw[0] = 1;
        FOR(i, 1, n) pw[i] = pw[i - 1] * 2 % MOD;

        it = SegmentTree(n);
        vector<int> st;

        FOR(i, 2, n) for (auto &e : adj[i]) if (e.F == i - 1) w[i - 1] = e.S;

        FOR(i, 1, n)
        {
            REP(j, 2) it.UpdateDist(1, i - 1, j);

            while (!st.empty() && w[i - 1] <= w[st.back()])
            {
                int j = st.back();
                st.pop_back();

                int idx = st.empty() ? 0 : st.back();
                it.UpdateDelta(idx + 1, j, 1LL * w[i - 1] * PowMod(w[j], MOD - 2) % MOD);
            }

            it.UpdateDelta((st.empty() ? 0 : st.back()) + 1, i - 1, w[i - 1]);
            if (i > 1) st.push_back(i - 1);

            res[i] = it.Get(1, i - 1);
        }

        it = SegmentTree(n);
        FORD(i, n, 1)
        {
            REP(j, 2) it.UpdateDist(i + 1, n, j);
            // Add(res[i], it.t2[1]);
        }

        FOR(u, 1, n) cout << res[u] << '\n';
    }
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    freopen(name".inp", "r", stdin);
    freopen(name".ans", "w", stdout);

    cin >> n;
    FOR(i, 2, n)
    {
        int u, v, w;
        cin >> u >> v >> w;
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    }

    if (Sub1::CheckSub()) return Sub1::Process(), 0;
    if (Sub3::CheckSub()) return Sub3::Process(), 0;
    // if (Sub5::CheckSub()) return Sub5::Process(), 0;

    return 0;
}