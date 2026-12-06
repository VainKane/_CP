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

int const N = 2e5 + 5;
int const inf = 1e9 + 9;
ll const oo = 8e18 + 19;

int n;
ii a[N];

ll Dist(ii x, ii y)
{
    ll a = x.F - y.F, b = x.S - y.S;
    return a * a + b * b;
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    cin >> n;
    FOR(i, 1, n) cin >> a[i].F >> a[i].S;

    sort(a + 1, a + n + 1);

    ll res = oo;
    int j = 1;

    set<ii> s;
    FOR(i, 1, n)
    {
        double d = sqrt(res);
        for (; a[i].F - a[j].F >= d; j++) s.erase({a[j].S, a[j].F});
        for (auto it = s.upper_bound({a[i].S - d, -inf}); it != s.end() && it->F < a[i].S + d; it++)
            mini(res, Dist({it->S, it->F}, a[i]));

        s.insert({a[i].S, a[i].F});
    }

    cout << res;

    return 0;
}