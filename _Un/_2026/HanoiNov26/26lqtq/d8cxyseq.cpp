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

int const N = 2e5 + 5;
ll const oo = 1e18 + 9;

struct SegmentTree
{
    vector<ll> t;
    int n;

    SegmentTree(int _n = 0)
    {
        n = _n;
        t.assign(4 * n, -oo);
    }

    void Update(int v, int l, int r, int pos, ll val)
    {
        if (l == r)
        {
            t[v] = val;
            return;
        }

        int mid = l + r >> 1;
        if (pos <= mid) Update(v << 1, l, mid, pos, val);
        else Update(v << 1 | 1, mid + 1, r, pos, val);

        t[v] = max(t[v << 1], t[v << 1 | 1]);
    }

    ll Get(int v, int l, int r, int left, int right)
    {
        if (l > right || r < left) return -oo;
        if (left <= l && right >= r) return t[v];

        int mid = l + r >> 1;
        ll val1 = Get(v << 1, l, mid, left, right);
        ll val2 = Get(v << 1 | 1, mid + 1, r, left, right);

        return max(val1, val2);
    }

    void Update(int pos, ll val) { Update(1, 1, n, pos, val); }
    ll Get(int l, int r) { return Get(1, 1, n, l, r); }
};

int n;

int a[N];
int x[N], y[N], c[N];

ll pre[N], dp[N];
SegmentTree it;

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    cin >> n;
    FOR(i, 1, n) cin >> a[i];
    FOR(i, 1, n) cin >> x[i] >> y[i] >> c[i];

    it = SegmentTree(n + 1);
    it.Update(1, 0);

    FOR(i, 1, n)
    {
        pre[i] = pre[i - 1] + a[i];
        dp[i] = max(dp[i - 1], it.Get(i - y[i] + 1, i - x[i] + 1) + pre[i] - c[i]);
        it.Update(i + 1, dp[i] - pre[i]);
    }

    cout << dp[n];

    return 0;
}