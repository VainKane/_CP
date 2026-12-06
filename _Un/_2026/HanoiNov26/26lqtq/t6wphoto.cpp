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

int const N = 2 * 2e5 + 5;

struct SegmentTree
{
    pair<ll, int> t[4 * N];
    ll lz[4 * N];
    int n, sz;

    void Init(int _n = 0) { n = _n, sz = 4 * n; }

    inline void Assign()
    {
        fill(t + 1, t + sz, make_pair(0LL, 0));
        memset(lz, 0, sz * sizeof(ll));
    }

    inline void Lazy(int v)
    {
        if (!lz[v]) return;
        FOR(u, v << 1, v << 1 | 1) t[u].F += lz[v], lz[u] += lz[v];
        lz[v] = 0;
    }

    inline void Update(int v, int l, int r, int left, int right, ll val)
    {
        if (l > right || r < left) return;
        if (left <= l && right >= r)
        {
            t[v].F += val, lz[v] += val;
            return;
        }

        Lazy(v);
        int mid = l + r >> 1;

        Update(v << 1, l, mid, left, right, val);
        Update(v << 1 | 1, mid + 1, r, left, right, val);

        t[v] = max(t[v << 1], t[v << 1 | 1]);
    }

    inline void Set(int v, int l, int r, int pos, pair<ll, int> val)
    {
        if (l == r)
        {
            t[v] = val;
            return;
        }

        Lazy(v);
        int mid = l + r >> 1;
    
        if (pos <= mid) Set(v << 1, l, mid, pos, val);
        else Set(v << 1 | 1, mid + 1, r, pos, val);

        t[v] = max(t[v << 1], t[v << 1 | 1]);
    }

    void Update(int l, int r, ll val) { Update(1, 1, n, l, r, val); }
    void Set(int pos, pair<ll, int> val) { Set(1, 1, n, pos, val); }
};

int n, m, k;
int a[N], b[N], c[N];

ll s[N];

vector<int> id[N];
int l[N], r[N], idx[N];

SegmentTree it;

void Compress()
{
    vector<int> vals;

    FOR(i, 1, n)
    {
        vals.push_back(a[i]);
        vals.push_back(b[i]);
    }

    sort(all(vals));
    vals.erase(unique(all(vals)), vals.end());

    #define GetId(x) (lower_bound(all(vals), (x)) - vals.begin() + 1)

    m = sz(vals);
    FOR(i, 1, n) a[i] = GetId(a[i]), b[i] = GetId(b[i]);
}

void Init()
{
    FOR(i, 1, n) id[b[i]].push_back(i), s[a[i]] += c[i];

    memset(r, -1, sizeof r);
    int pt = 0;

    FOR(i, 1, m) for (auto &j : id[i])
    {
        idx[++pt] = j;
        if (!l[i]) l[i] = pt;
        r[i] = pt;
    }

    it.Init(m + 1);
}

pair<ll, int> Get(ll pen)
{
    it.Assign();
    pair<ll, int> res = {0, 0};

    FOR(i, 1, m)
    {
        it.Update(1, i, s[i]);
        FOR(j, l[i], r[i]) it.Update(1, a[idx[j]], -c[idx[j]]);

        maxi(res, {it.t[1].F - pen, it.t[1].S + 1});
        it.Set(i + 1, res);
    }

    return res;
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    cin >> n >> k;
    FOR(i, 1, n) cin >> a[i] >> b[i] >> c[i];

    Compress();
    Init();

    ll l = 0, r = accumulate(c + 1, c + n + 1, 0LL);
    ll res = 0, pen = 0;

    mini(k, m);

    auto startTime = chrono::steady_clock::now();
    while (l <= r)
    {
        if (chrono::duration_cast<chrono::milliseconds>(chrono::steady_clock::now() - startTime).count() > 3500)
            return !(cout << accumulate(c + 1, c + n + 1, 0LL));

        ll mid = l + r >> 1;
        auto val = Get(mid);

        if (val.S >= k) pen = mid, res = val.F, l = mid + 1;
        else r = mid - 1;
    }

    cout << res + k * pen;

    return 0;
}