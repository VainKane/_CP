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
#define name "TPTMDT"

using ll = long long;
using ii = pair<int, int>;

template <class T> bool maxi(T &x, T const &y) { return x < y ? x = y, 1 : 0; }
template <class T> bool mini(T &x, T const &y) { return x > y ? x = y, 1 : 0; }

int const N = 2009;
ll const oo = 1e18 + 3;

int n, k;
int s[N], t[N];

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    freopen(name".inp", "r", stdin);
    freopen(name".out", "w", stdout);

    cin >> n >> k;
    FOR(i, 1, n) cin >> s[i] >> t[i];

    ll res = oo;
    FOR(u, 1, n) FOR(v, u + 1, n)
    {
        ll cost = 0;
        FOR(i, 1, k) cost += min({abs(s[i] - u) + abs(v - t[i]) + 1, abs(s[i] - v) + abs(u - t[i]) + 1, abs(s[i] - t[i])});
        mini(res, cost);
    }

    cout << res;

    return 0;
}
