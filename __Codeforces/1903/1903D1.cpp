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

int n, q;
int a[N];

ll b[N];

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    cin >> n >> q;
    FOR(i, 1, n) cin >> a[i];

    while (q--)
    {
        ll k; cin >> k;

        FOR(i, 1, n) b[i] = a[i];

        ll res = 0;
        FORD(i, 60, 0)
        {
            auto Get = [=]() -> ll
            {
                ll req = 0;
                FOR(j, 1, n) if (!BIT(i, b[j]))
                {
                    req += MK(i) - ((MK(i) - 1) & b[j]);
                    if (req > k) return -1;
                }

                return req;
            };

            ll req = Get();
            if (req != -1 && k >= req)
            {
                res ^= MK(i), k -= req;
                FOR(j, 1, n) if (!BIT(i, b[j])) b[j] += MK(i) - ((MK(i) - 1) & b[j]);
            }
        }

        cout << res << '\n';
    }

    return 0;
}