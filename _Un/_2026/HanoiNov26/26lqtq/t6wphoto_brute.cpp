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
#define name "popcorn"

using ll = long long;
using ii = pair<int, int>;

template <class T> bool maxi(T &x, T const &y) { return x < y ? x = y, 1 : 0; }
template <class T> bool mini(T &x, T const &y) { return x > y ? x = y, 1 : 0; }

int const N = 2 * 2e5 + 5;
// int const M = 1e6 + 5;

struct SegmentTree
{
    vector<ll> t, lz;
    int n;

    void Build(int v, int l, int r, ll a[])
    {
        if (l == r)
        {
            t[v] = a[l - 1];
            return;
        }

        int mid = l + r >> 1;
        Build(v << 1, l, mid, a);
        Build(v << 1 | 1, mid + 1, r, a);

        t[v] = max(t[v << 1], t[v << 1 | 1]);
    }

    SegmentTree(int _n = 0)
    {
        n = _n;
        t.assign(4 * n, 0);
        lz.assign(4 * n, 0);
    }

    void Reset() { t = lz = vector<ll>(4 * n, 0); }

    void Lazy(int v)
    {
        if (lz[v])
        {
            FOR(u, v << 1, v << 1 | 1) t[u] += lz[v], lz[u] += lz[v];
            lz[v] = 0;
        }
    }

    void Update(int v, int l, int r, int left, int right, ll val)
    {
        if (l > right || r < left) return;
        if (left <= l && right >= r)
        {
            t[v] += val, lz[v] += val;
            return;
        }

        Lazy(v);
        int mid = l + r >> 1;
        
        Update(v << 1, l, mid, left, right, val);
        Update(v << 1 | 1, mid + 1, r, left, right, val);

        t[v] = max(t[v << 1], t[v << 1 | 1]);
    }

    ll Get(int v, int l, int r, int left, int right)
    {
        if (l > right || r < left) return 0;
        if (left <= l && right >= r) return t[v];

        Lazy(v);
        int mid = l + r >> 1;

        ll val1 = Get(v << 1, l, mid, left, right);
        ll val2 = Get(v << 1 | 1, mid + 1, r, left, right);

        return max(val1, val2);
    }

    ll Get(int l, int r)
    {
        if (l < 1 || r > n || l > r) return 0;
        return Get(1, 1, n, l, r);
    }

    void Update(int l, int r, ll val)
    {
        if (l < 1 || r > n || l > r) return;
        Update(1, 1, n, l, r, val);
    }
};

int n, m, k;
int a[N], b[N], c[N];

vector<int> id[N];
ll s[N];

ll dp[2][N];
SegmentTree it;

vector<int> vals;
#define GetId(x) (lower_bound(all(vals), (x)) - vals.begin() + 1)

void Compress()
{
    FOR(i, 1, n)
    {
        vals.push_back(a[i]);
        vals.push_back(b[i]);
    }

    sort(all(vals));
    vals.erase(unique(all(vals)), vals.end());

    m = sz(vals);
    FOR(i, 1, n) a[i] = GetId(a[i]), b[i] = GetId(b[i]);
}

void Init()
{
    FOR(i, 1, n) id[b[i]].push_back(i), s[a[i]] += c[i];
    it = SegmentTree(m + 1);
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    // freopen(name".in", "r", stdin);
    // freopen(name".out", "w", stdout);

    cin >> n >> k;
    FOR(i, 1, n) cin >> a[i] >> b[i] >> c[i];

    Compress();
    Init();

    bool cur = 1;
    REP(haha, k)
    {
        it.Reset();
        cur ^= 1;

        FOR(i, 0, m)
        {
            it.Update(1, i, s[i]);
            for (auto &j : id[i]) it.Update(1, a[j], -c[j]);

            dp[cur][i] = max(dp[cur][max(i - 1, 0)], it.t[1]);
            it.Update(i + 1, i + 1, dp[!cur][i]);
        }
    }

    cout << dp[cur][m];

    return 0;
}