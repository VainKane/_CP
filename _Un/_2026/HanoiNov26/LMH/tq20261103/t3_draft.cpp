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

int n, k, d, q;

ii a[N];

ll pre[N];
pair<ll, int> dp[N];

int l[N];

void Init()
{
    FOR(i, 1, n)
    {
        pre[i] = pre[i - 1] + a[i].S;
        l[i] = l[i - 1];
        while (a[l[i] + 1].F < a[i].F - d) l[i]++;
    }
}

pair<ll, int> Get(ll c)
{
    FOR(i, 1, n) dp[i] = max(dp[i - 1], {dp[l[i]].F + pre[i] - pre[l[i]] - c, dp[l[i]].S + 1});
    return dp[n];
}

bool FullCover()
{
    int cnt = 0;
    
    int j = 1;
    for (int i = 1; i <= n; i = j)
    {
        for (; j <= n && a[j].F - a[i].F <= d; j++);
        cnt++;
    }

    return cnt <= k;
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    cin >> n >> q;
    FOR(i, 1, n) cin >> a[i].F;
    FOR(i, 1, n) cin >> a[i].S;

    sort(a + 1, a + n + 1);

    while (q--)
    {
        cin >> k >> d;
        Init();

        if (FullCover())
        {
            ll res = 0;
            FOR(i, 1, n) res += a[i].S;
            cout << res << '\n';
            continue;
        }

        ll l = 0, r = 1e14;
        ll res = 0;

        while (l <= r)
        {
            ll mid = l + r >> 1;

            auto val = Get(mid);
            if (val.S >= k) res = val.F + k * mid, r = mid - 1;
            else r = mid - 1;
        }

        cout << res << '\n';
    }

    return 0;
}