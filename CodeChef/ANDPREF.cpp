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

int n;
int cnt[MK(20)];
ll dp[MK(20)];

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    int t; cin >> t;
    while (t--)
    {
        cin >> n;

        memset(cnt, 0, n * sizeof(int));
        memset(dp, 0, n * sizeof(ll));

        FOR(i, 1, n)
        {
            int x; cin >> x;
            cnt[x]++;
            dp[x] += x;
        }

        REP(i, 20) REP(mask, n) if (BIT(i, mask)) cnt[mask ^ MK(i)] += cnt[mask];

        FORD(mask, n - 1, 0) for (int tmp = mask; tmp; tmp ^= tmp & -tmp)
        {
            int sub = mask ^ MK(__builtin_ctz(tmp));
            maxi(dp[sub], dp[mask] + (ll)sub * (cnt[sub] - cnt[mask]));
        }

        cout << dp[0] << '\n';
    }

    return 0;
}