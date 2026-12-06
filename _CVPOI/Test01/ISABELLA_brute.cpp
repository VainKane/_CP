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

ll Ceil(ll a, ll b)
{
    if (b < 0) a = -a, b = -b;
    return (a ^ b) < 0 ? a / b : (a + b - 1) / b;
}

struct Segment
{
    int x;
    ll a, b;

    ll Val() { return a * x + b; }
    ll operator ()(int x) { return x * a + b; }
};

struct ConvexHullTrick
{
    vector<Segment> seg;
    int id = 0;

    void Reset() { seg.clear(); id = 0; }
    void Add(ll a, ll b)
    {
        while (!seg.empty())
        {
            if (seg.back().Val() >= seg.back().x * a + b) seg.pop_back();
            else break;
        }

        if (seg.empty()) seg.push_back({0, a, b});
        else
        {
            if (a == seg.back().a) return;
            ll x = Ceil(b - seg.back().b, seg.back().a - a);
            mini(x, 1LL * N); maxi(x, 0LL);
            seg.push_back({x, a, b});
        }
    }

    ll Get(int x)
    {
        for (mini(id, sz(seg)); id < sz(seg) && seg[id].x <= x; id++); id--;
        return seg[id](x);
    }
} cht;

int n, k;
ll c;

ll v[N];

ll pre[N], preI[N];
ll dp[2][N];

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

    bool cur = 1;
    memset(dp, 0x3f, sizeof dp);
    dp[cur][0] = 0;
    
    FOR(j, 1, k)
    {
        cur ^= 1;
        memset(dp[cur], 0x3f, (n + 1) * sizeof(ll));

        cht.Reset();
        FOR(i, 1, n)
        {
            cht.Add(-2 * pre[i - 1], dp[!cur][i - 1] + preI[i - 1]);
            dp[cur][i] = min(dp[!cur][i], cht.Get(i) + 2 * i * (c + pre[i]) - preI[i]);
        }
    }

    cout << dp[cur][n];

    return 0;
}