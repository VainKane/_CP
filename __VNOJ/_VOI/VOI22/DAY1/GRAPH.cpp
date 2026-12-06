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
#define name "GRAPH"

using ll = long long;
using ii = pair<int, int>;

template <class T> bool maxi(T &x, T const &y) { return x < y ? x = y, 1 : 0; }
template <class T> bool mini(T &x, T const &y) { return x > y ? x = y, 1 : 0; }

int const N = 2009;
int const MOD = 1e9 + 7;

void Add(int &x, int const &y)
{
    x += y;
    if (x >= MOD) x -= MOD;
}

int n, b;
int a[N];

int dp[N][N];

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    freopen(name".inp", "r", stdin);
    freopen(name".out", "w", stdout);

    cin >> n >> b;
    FOR(i, 1, n) cin >> a[i];

    dp[n + 1][0] = 1;
    FORD(i, n, 1)
    {
        if (a[i] != -1) FOR(j, (a[i] > 0), b - a[i] + (a[i] > 0))
            dp[i][j] = dp[i + 1][j - (a[i] > 0)];

        else FOR(j, 0, min(b, n - i + 1))
        {
            dp[i][j] = dp[i + 1][j];
            if (j) dp[i][j] = (dp[i][j] + (ll)dp[i + 1][j - 1] * min(i - 1, b - j + 1)) % MOD;
        }
    }

    int res = 0;
    FOR(i, 0, n) Add(res, dp[1][i]);
    cout << res;

    return 0;
}