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

int const N = 1e6 + 5;

__int128 Ceil(__int128 a, __int128 b) { return (a / b < 0) ? a / b : (a + b - 1) / b; }

struct Segment
{
    int x, cnt;
    __int128 a, b;

    Segment(int _x = 0, __int128 _a = 0, __int128 _b = 0, int _cnt = 0) { x = _x, a = _a, b = _b, cnt = _cnt; }

    __int128 Val() { return a * x + b; }
    __int128 operator ()(int x) { return x * a + b; }
};

struct ConvexHullTrick
{
    vector<Segment> seg;
    int id = 0;

    void Reset() { seg.clear(); id = 0; }
    void Add(__int128 a, __int128 b, int cnt)
    {
        while (!seg.empty())
        {
            __int128 bVal = seg.back().Val();
            __int128 curVal = seg.back().x * a + b;

            if (bVal > curVal || (bVal == curVal && seg.back().cnt >= cnt)) seg.pop_back();
            else break;
        }

        if (seg.empty()) seg.push_back({0, a, b, cnt});
        else
        {
            if (a == seg.back().a) return;

            __int128 u = seg.back().a - a;
            __int128 v = b - seg.back().b;
            __int128 x = Ceil(v, u);

            x += v % u == 0 && cnt >= seg.back().cnt;
            x = max((__int128)0, min(x, (__int128)N));
            seg.push_back({(int)x, a, b, cnt});
        }
    }

    pair<__int128, int> Get(int x)
    {
        for (mini(id, sz(seg)); id < sz(seg) && seg[id].x <= x; id++); id--;
        return {seg[id](x), seg[id].cnt};
    }
} cht;

int n, k;
ll c;

ll v[N];

ll pre[N], preI[N];
pair<__int128, int> dp[N];

pair<__int128, int> Get(ll pen)
{
    cht.Reset();
    FOR(i, 1, n)
    {
        cht.Add(-2 * pre[i - 1], dp[i - 1].F + preI[i - 1], dp[i - 1].S);
        auto val = cht.Get(i);
        dp[i] = {val.F + pen + 2 * i * (c + pre[i]) - preI[i], val.S + 1};
    }

    return dp[n];
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    cin >> n >> k >> c;
    FOR(i, 1, n) cin >> v[i];

    FOR(i, 1, n)
    {
        pre[i] = pre[i - 1] + v[i];
        preI[i] = preI[i - 1] + i * v[i];
    }

    ll l = 0, r = 4e18;
    ll res = 0;

    while (l <= r)
    {
        ll mid = l + r >> 1;
        auto val = Get(mid);

        if (val.S <= k) res = val.F - (__int128)k * mid, r = mid - 1;
        else l = mid + 1;
    }

    cout << res;

    return 0;
}