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

int const N = 5009;

int n, q, k, d;
ii a[N];

int l[N];

ll dp[N][N];
ll pre[N];

void Init()
{
    FOR(i, 1, n)
    {
        pre[i] = pre[i - 1] + a[i].S;
        l[i] = l[i - 1];
        while (a[l[i] + 1].F < a[i].F - d) l[i]++;
    }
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

        memset(dp, 0, sizeof dp);
        FOR(i, 1, n) FOR(j, 1, k) dp[i][j] = max(dp[i - 1][j], dp[l[i]][j - 1] + pre[i] - pre[l[i]]);
        cout << dp[n][k] << '\n';
    }

    return 0;
}