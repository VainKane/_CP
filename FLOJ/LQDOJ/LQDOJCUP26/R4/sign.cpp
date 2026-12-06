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
#define name "sign"

using ll = long long;
using ii = pair<int, int>;

template <class T> bool maxi(T &x, T const &y) { return x < y ? x = y, 1 : 0; }
template <class T> bool mini(T &x, T const &y) { return x > y ? x = y, 1 : 0; }

int const N = 109;

int k, m;
ll n;

ll pw[N];
char res[N], tmp[N];

ll val = 0;

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    freopen(name".inp", "r", stdin);
    freopen(name".out", "w", stdout);

    cin >> k;

    FOR(i, 1, 100)
    {
        pw[i] = 1;
        REP(j, k) pw[i] = pw[i] * i;
    }

    int t; cin >> t;
    while (t--)
    {
        cin >> n;

        FOR(r, 1, 100)
        {
            ll sum = 0;

            FORD(i, r, 1)
            {
                if (sum < n) tmp[i] = '+', sum += pw[i];
                else tmp[i] = '-', sum -= pw[i];
            }

            if (abs(sum - n) < abs(val - n))
            {
                m = r, val = sum;
                FOR(i, 1, m) res[i] = tmp[i];
            }
        }

        cout << m << ' ';
        FOR(i, 1, m) cout << res[i];
        cout << '\n';
    }

    return 0;
}