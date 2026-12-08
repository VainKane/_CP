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
#define name "SSEQ"

using ll = long long;
using ii = pair<int, int>;

template <class T> bool maxi(T &x, T const &y) { return x < y ? x = y, 1 : 0; }
template <class T> bool mini(T &x, T const &y) { return x > y ? x = y, 1 : 0; }

int const N = 1e5 + 5;
ll const oo = 1e18 + 3;

struct Data
{
    int l, r, w;
    void Input() { cin >> l >> r >> w; }
    bool operator < (Data const other) const { return r < other.r; }
};

struct SegmentTree
{
    vector<ll> t, lz;
    int n;

    SegmentTree(int _n = 0)
    {
        n = _n;
        t = lz = vector<ll>(4 * n, 0);
    }

    void Lazy(int v)
    {
        if (lz[v])
        {
            FOR(u, v << 1, v << 1 | 1) t[u] += lz[v], lz[u] += lz[v];
            lz[v] = 0;
        }
    }

    void Update(int v, int l, int r, int left, int right, int val)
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

    void Update(int l, int r, int val)
    {
        if (l < 1 || r > n || l > r) return;
        Update(1, 1, n, l, r, val);
    }
};

int n;
Data a[N];

namespace Sub2
{
    bool CheckSub() { return n <= 2000; }

    int m;

    void Compress()
    {
        vector<int> vals;

        FOR(i, 1, n)
        {
            vals.push_back(a[i].l);
            vals.push_back(a[i].r);
        }

        sort(all(vals));
        vals.erase(unique(all(vals)), vals.end());

        FOR(i, 1, n)
        {
            a[i].l = lower_bound(all(vals), a[i].l) - vals.begin() + 1;
            a[i].r = lower_bound(all(vals), a[i].r) - vals.begin() + 1;
        }

        m = sz(vals);
    }

    void Process()
    {
        sort(a + 1, a + n + 1);
        Compress();

        ll res = 0;
        FOR(l, 1, m)
        {
            int idx = 1;
            ll sum = 0;

            FOR(r, l, m)
            {
                for (; idx <= n && a[idx].r <= r; idx++) if (a[idx].l >= l) sum += a[idx].w;
                maxi(res, sum);
            }
        }

        cout << res;
    }
}

namespace Sub3
{
    bool CheckSub()
    {
        FOR(i, 1, n) if (a[i].r - a[i].l != a[1].r - a[1].l) return false;
        return true;
    }

    int const N = 1e6 + 5;

    ll pre[N];

    void Process()
    {
        FOR(i, 1, n) pre[a[i].r] += a[i].w;
        
        ll res = 0, mn = 0;
        FOR(i, 1, 1e6)
        {
            pre[i] += pre[i - 1];
            maxi(res, pre[i] - mn);
            mini(mn, pre[i]);
        }

        cout << res;
    }
}

namespace Sub4
{
    bool CheckSub() { return true; }

    SegmentTree it(1e6);

    void Process()
    {
        sort(a + 1, a + n + 1);

        ll res = 0;
        for (int i = 1, j = 1; i <= n; i = j)
        {
            for (; j <= n && a[j].r == a[i].r; j++) it.Update(1, a[j].l, a[j].w);
            maxi(res, it.t[1]);
        }

        cout << res;
    }
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    freopen(name".inp", "r", stdin);
    freopen(name".ans", "w", stdout);

    cin >> n;
    FOR(i, 1, n) a[i].Input();

    if (Sub2::CheckSub()) return Sub2::Process(), 0;
    if (Sub3::CheckSub()) return Sub3::Process(), 0;
    if (Sub4::CheckSub()) return Sub4::Process(), 0;

    return 0;
}