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

int n;
int a[N];

int cnt[MK(20)];
int f[MK(20)], g[MK(20)];

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    cin >> n;
    FOR(i, 1, n) cin >> a[i], cnt[a[i]]++;

    FOR(i, 1, n) f[a[i]] = g[a[i]] = cnt[a[i]];

    REP(i, 20) REP(mask, MK(20)) if (BIT(i, mask))
        f[mask] += f[mask ^ MK(i)], g[mask ^ MK(i)] += g[mask];

    FOR(i, 1, n) cout << f[a[i]] << ' ' << g[a[i]] << ' ' << n - f[(MK(20) - 1) ^ a[i]] << '\n';

    return 0;
}