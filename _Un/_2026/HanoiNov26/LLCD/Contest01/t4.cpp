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
ll dp[MK(21)];

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    cin >> n;
    n++;

    dp[0] = 1;
    REP(mask, MK(n)) for (int tmp = mask; tmp; tmp ^= tmp & -tmp)
    {
        int i = __builtin_ctz(tmp);
        bool chk = true;

        for (int haha = mask ^ MK(i); haha; haha ^= haha & -haha)
        {
            int j = __builtin_ctz(haha);
            if ((j & i) == i)
            {
                chk = false;
                break;
            }
        }

        if (chk) dp[mask] += dp[mask ^ MK(i)];
    }

    cout << dp[MK(n) - 1];

    return 0;
}