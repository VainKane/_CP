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
#define name "KPM"

using ll = long long;
using ii = pair<int, int>;

template <class T> bool maxi(T &x, T const &y) { return x < y ? x = y, 1 : 0; }
template <class T> bool mini(T &x, T const &y) { return x > y ? x = y, 1 : 0; }

int const N = 2009;
ll const oo = 1e18 + 3;

int m, n;
int a[N][N], mx[4][N][N];

ll pre[4][N][N];

ll pre01[N][N], suf12[N][N];
ll suf32[N][N], pre03[N][N];

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    freopen(name".inp", "r", stdin);
    freopen(name".out", "w", stdout);

    cin >> m >> n;
    FOR(i, 1, m) FOR(j, 1, n) cin >> a[i][j];

    FOR(i, 1, m)
    {
        FOR(j, 1, n)
        {
            mx[0][i][j] = max({mx[0][i - 1][j], mx[0][i][j - 1], a[i][j]});
            pre[0][i][j] = pre[0][i - 1][j] + pre[0][i][j - 1] - pre[0][i - 1][j - 1] + mx[0][i][j] - a[i][j];
        }

        FORD(j, n, 1)
        {
            mx[1][i][j] = max({mx[1][i - 1][j], mx[1][i][j + 1], a[i][j]});
            pre[1][i][j] = pre[1][i - 1][j] + pre[1][i][j + 1] - pre[1][i - 1][j + 1] + mx[1][i][j] - a[i][j];
        }
    }

    FORD(i, m, 1)
    {
        FOR(j, 1, n)
        {
            mx[3][i][j] = max({mx[3][i + 1][j], mx[3][i][j - 1], a[i][j]});
            pre[3][i][j] = pre[3][i + 1][j] + pre[3][i][j - 1] - pre[3][i + 1][j - 1] + mx[3][i][j] - a[i][j];
        }

        FORD(j, n, 1)
        {
            mx[2][i][j] = max({mx[2][i + 1][j], mx[2][i][j + 1], a[i][j]});
            pre[2][i][j] = pre[2][i + 1][j] + pre[2][i][j + 1] - pre[2][i + 1][j + 1] + mx[2][i][j] - a[i][j];
        }
    }

    FOR(i, 1, m) FOR(j, 1, n)
    {
        pre01[i][j] = pre01[i - 1][j] + max(0, mx[1][i][j + 1] - mx[0][i][j]);
        pre03[i][j] = pre03[i][j - 1] + max(0, mx[3][i + 1][j] - mx[0][i][j]);
    }

    FORD(i, m, 1) FORD(j, n, 1)
    {
        suf12[i][j] = suf12[i][j + 1] + max(0, mx[2][i + 1][j] - mx[1][i][j]);
        suf32[i][j] = suf32[i + 1][j] + max(0, mx[2][i][j + 1] - mx[3][i][j]);
    }

    ll res = oo;
    FOR(i, 1, m) FOR(j, 1, n)
    {
        int y = max({mx[1][i][j + 1], mx[2][i + 1][j + 1]});
        int u = max({mx[3][i + 1][j], mx[2][i + 1][j + 1]});
        int x = max({mx[0][i][j], y, u});

        mini(res,
        pre[0][i][j] + pre[1][i][j + 1] + pre[2][i + 1][j + 1] + pre[3][i + 1][j] + 
        pre01[i - 1][j] + suf12[i][j + 2] + suf32[i + 2][j] + pre03[i][j - 1] +
        x - mx[0][i][j] + y - mx[1][i][j + 1] + u - mx[3][i + 1][j]
        );
    }

    cout << res;

    return 0;
}