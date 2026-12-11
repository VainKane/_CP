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

int const MOD = 1e9 + 7;

void Add(int &x, int const &y)
{
    x += y;
    if (x >= MOD) x -= MOD;
}

void Sub(int &x, int const &y)
{
    x -= y;
    if (x < 0) x += MOD;
}

int n;

int f[MK(20)], g[MK(20)], h[MK(20)];
int sos[MK(20)];

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    cin >> n;
    REP(i, MK(n)) cin >> f[i];
    REP(i, MK(n)) cin >> g[i];
    REP(i, MK(n)) cin >> h[i];

    REP(i, n) REP(mask, MK(n)) if (BIT(i, mask))
    {
        Add(f[mask], f[mask ^ MK(i)]);
        Add(g[mask], g[mask ^ MK(i)]);
        Add(h[mask], h[mask ^ MK(i)]);
    }

    REP(mask, MK(n)) sos[mask] = 1LL * f[mask] * g[mask] % MOD * h[mask] % MOD;

    REP(i, n) REP(mask, MK(n)) if (BIT(i, mask)) Sub(sos[mask], sos[mask ^ MK(i)]);

    int res = 0;
    REP(mask, MK(n)) res = (res + MK(__builtin_popcount(mask)) * sos[mask]) % MOD;
    cout << res;

    return 0;
}