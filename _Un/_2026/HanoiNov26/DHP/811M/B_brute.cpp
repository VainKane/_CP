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

int const N = 309;
ll const oo = 1e18 + 9;

int m, n, q;
int a[N][N];

ll f[N][N];

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    cin >> m >> n >> q;
    FOR(i, 1, m) FOR(j, 1, n) cin >> a[i][j];

    while (q--)
    {
        int x1, y1, x2, y2;
        cin >> x1 >> x2 >> y1 >> y2;

        ll res = oo;
        FOR(i, x1, x2) FOR(j, y1, y2)
        {
            memset(f, -0x3f, sizeof f);
            f[x1][y1] = a[x1][y1];

            FOR(x, x1, x2) FOR(y, y1, y2) if (x != i || y != j)
            {
                maxi(f[x + 1][y], f[x][y] + a[x + 1][y]);
                maxi(f[x][y + 1], f[x][y] + a[x][y + 1]);
            }

            if (f[x2][y2] > -oo) mini(res, f[x2][y2]);
        }

        cout << res << '\n';
    }

    return 0;
}