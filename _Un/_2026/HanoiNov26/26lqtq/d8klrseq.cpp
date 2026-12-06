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

int const N = 3e5 + 5;
ll const oo = 1e18 + 9;

int n, k, l, r;

ll pre[N];
pair<ll, int> dp[N];

pair<ll, int> Get(ll c)
{
    deque<int> dq;
    int j = 0;

    FOR(i, 1, n) dp[i] = {0, 0};
    FOR(i, 1, n)
    {
        for (; j <= i - l; j++)
        {
            auto val = make_pair(dp[j].F - pre[j], dp[j].S);
            while (!dq.empty() && make_pair(dp[dq.back()].F - pre[dq.back()], dp[dq.back()].S) <= val) dq.pop_back();
            dq.push_back(j);
        }

        while (!dq.empty() && dq.front() < i - r) dq.pop_front();

        dp[i] = dp[i - 1];
        if (!dq.empty()) maxi(dp[i], make_pair(dp[dq.front()].F + pre[i] - pre[dq.front()] - c, dp[dq.front()].S + 1));
    }

    return dp[n];
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    cin >> n >> k >> l >> r;
    FOR(i, 1, n)
    {
        int x; cin >> x;
        pre[i] = pre[i - 1] + x;
    }

    ll l = -3e14, r = 3e14;
    ll res = 0;

    while (l <= r)
    {
        ll mid = l + r >> 1;
        auto val = Get(mid);

        if (val.S >= k) res = val.F + k * mid, l = mid + 1;
        else r = mid - 1;
    }

    cout << res;

    return 0;
}