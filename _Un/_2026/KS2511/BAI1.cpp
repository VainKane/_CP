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
#define name "BAI1"

using ll = long long;
using ii = pair<int, int>;

template <class T> bool maxi(T &x, T const &y) { return x < y ? x = y, 1 : 0; }
template <class T> bool mini(T &x, T const &y) { return x > y ? x = y, 1 : 0; }

int const N = MK(10);

int n, k;

int a[N];
bool dp[N][N];

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    freopen(name".inp", "r", stdin);
    freopen(name".out", "w", stdout);

    int t; cin >> t;
    while (t--)
    {
        cin >> n >> k;
        REP(i, n) cin >> a[i];

        memset(dp, 0, sizeof dp);
        dp[0][0] = 1;

        REP(i, n) REP(x, MK(10)) if (dp[i][x])
            dp[i + 1][x & a[i]] = dp[i + 1][x | a[i]] = 1;

        cout << (dp[n][k] ? "YES\n" : "NO\n");
    }

    return 0;
}