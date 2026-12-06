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

int n, m;
int cnt[MK(20)], dp[MK(20)];

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    int t; cin >> t;
    while (t--)
    {
        cin >> m >> n;

        memset(cnt, 0, sizeof cnt);
        FOR(i, 1, n)
        {
            string s; cin >> s;

            int mask = 0;
            REP(j, m) if (s[j] == '1') mask ^= MK(j);
            cnt[mask]++;
        }

        REP(i, m) REP(mask, MK(m)) if (BIT(i, mask)) cnt[mask ^ MK(i)] += cnt[mask];

        memset(dp, 0x3f, sizeof dp);
        dp[0] = 0;

        REP(mask, MK(m)) for (int tmp = mask; tmp; tmp ^= tmp & -tmp)
        {
            int i = __builtin_ctz(tmp);
            mini(dp[mask], dp[mask ^ MK(i)] + cnt[mask ^ MK(i)]);
        }

        cout << dp[MK(m) - 1] << '\n';
    }

    return 0;
}