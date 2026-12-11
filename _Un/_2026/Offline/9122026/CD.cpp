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
#define name "CD"

using ll = long long;
using ii = pair<int, int>;

template <class T> bool maxi(T &x, T const &y) { return x < y ? x = y, 1 : 0; }
template <class T> bool mini(T &x, T const &y) { return x > y ? x = y, 1 : 0; }

int const N = 2e5 + 5;
int const oo = 1e9 + 9;

struct SegmentTree
{
    vector<pair<ll, int>> t;
    vector<ll> lz;
    int n;

    void Build(int v, int l, int r)
    {
        if (l == r)
        {
            t[v].S = -l;
            return;
        }

        int mid = l + r >> 1;
        Build(v << 1, l, mid);
        Build(v << 1 | 1, mid + 1, r);
    }

    SegmentTree(int _n = 0)
    {
        n = _n;
        t.assign(4 * n, {0LL, 0});
        lz.assign(4 * n, 0);
        if (n) Build(1, 1, n);
    }

    void Lazy(int v)
    {
        if (lz[v])
        {
            FOR(u, v << 1, v << 1 | 1) t[u].F += lz[v], lz[u] += lz[v];
            lz[v] = 0;
        }
    }

    void Update(int v, int l, int r, int left, int right, int val)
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

    pair<ll, int> Get(int v, int l, int r, int left, int right)
    {
        if (l > right || r < left) return {0LL, 0};
        if (left <= l && right >= r) return t[v];

        Lazy(v);
        int mid = l + r >> 1;

        auto v1 = Get(v << 1, l, mid, left, right);
        auto v2 = Get(v << 1 | 1, mid + 1, r, left, right);

        return max(v1, v2);
    }

    void Update(int l, int r, int val)
    {
        if (l < 1 || r > n || l > r) return;
        Update(1, 1, n, l, r, val);
    }

    pair<ll, int> Get(int l, int r)
    {
        if (l < 1 || r > n || l > r) return {0LL, 0};
        return Get(1, 1, n, l, r);
    }
};

int n, k;
int a[N];
SegmentTree it;

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    freopen(name".inp", "r", stdin);
    freopen(name".out", "w", stdout);

    cin >> n >> k;
    FOR(i, 1, n) cin >> a[i];

    it = SegmentTree(n);
    vector<int> stMn, stMx;

    ll res = 0;
    ii haha = {-1, -1};

    FOR(i, 1, n)
    {
        int idx = stMn.empty() ? 0 : stMn.back();
        it.Update(idx + 1, i, a[i]);

        while (!stMn.empty() && a[stMn.back()] >= a[i])
        {
            int j = stMn.back();
            stMn.pop_back();

            int idx = stMn.empty() ? 0 : stMn.back();
            it.Update(idx + 1, j, a[i] - a[j]);
        }

        stMn.push_back(i);

        idx = stMx.empty() ? 0 : stMx.back();
        it.Update(idx + 1, i, a[i]);

        while (!stMx.empty() && a[stMx.back()] <= a[i])
        {
            int j = stMx.back();
            stMx.pop_back();

            int idx = stMx.empty() ? 0 : stMx.back();
            it.Update(idx + 1, j, a[i] - a[j]);
        }

        stMx.push_back(i);

        auto val = it.Get(1, i - k + 1);
        ii hihi = {i + val.S + 1, -val.S - 1};

        if (maxi(res, val.F)) haha = hihi;
        else if (res == val.F) maxi(haha, hihi);
    }

    cout << res << ' ' << haha.S << ' ' << haha.S + haha.F - 1;

    return 0;
}
