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
ll const oo = 1e18 + 9;

struct SegmentTree
{
    vector<ll> t, lz;
    int n;

    SegmentTree(int _n = 0)
    {
        n = _n;
        t.assign(4 * n, -oo);
        lz.assign(4 * n, 0);
    }

    void Build(int v, int l, int r, ll a[])
    {
        lz[v] = 0;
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

    ll Get(int v, int l, int r, int left, int right)
    {
        if (l > right || r < left) return -oo;
        if (left <= l && right >= r) return t[v];

        Lazy(v);
        int mid = l + r >> 1;

        ll val1 = Get(v << 1, l, mid, left, right);
        ll val2 = Get(v << 1 | 1, mid + 1, r, left, right);

        return max(val1, val2);
    }

    void Update(int l, int r, int val)
    {
        if (l > r) return;
        Update(1, 1, n, l, r, val);
    }

    ll Get(int l, int r)
    {
        if (l > r) return -oo;
        return Get(1, 1, n, l, r);
    }
};

int n, k;
int a[3][N];

ll dp[N];
SegmentTree it;

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    cin >> n >> k;
    REP(j, 3) FOR(i, 1, n) cin >> a[j][i];

    int mn[3];
    memset(mn, 0x3f, sizeof mn);
    REP(z, 3) FOR(i, 1, n) mini(mn[z], a[z][i]), dp[i] += mn[z];
    
    it = SegmentTree(n);
    it.Build(1, 1, n, dp);

    REP(haha, k - 1)
    {
        vector<int> st[3];
        FOR(i, 1, n)
        {
            REP(z, 3)
            {
                while (!st[z].empty() && a[z][i] <= a[z][st[z].back()])
                {
                    int r = st[z].back();
                    st[z].pop_back();
                    
                    int l = st[z].empty() ? 0 : st[z].back();
                    it.Update(l + 1, r, a[z][i] - a[z][r]);
                }

                it.Update(i, i, a[z][i]);
                st[z].push_back(i);
            }

            dp[i] = it.Get(1, i);
        }

        it.Build(1, 1, n, dp);
    }

    cout << dp[n];

    return 0;
}