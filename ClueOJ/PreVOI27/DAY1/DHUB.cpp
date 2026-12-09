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
#define name "DHUB"

using ll = long long;
using ii = pair<int, int>;

template <class T> bool maxi(T &x, T const &y) { return x < y ? x = y, 1 : 0; }
template <class T> bool mini(T &x, T const &y) { return x > y ? x = y, 1 : 0; }

int const N = 2e5 + 5;
int const MOD = 1e9 + 7;

int n, q;

int f[N];
int w, sum3, sum4;

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    // freopen(name".inp", "r", stdin);
    // freopen(name".out", "w", stdout);

    cin >> n >> q;
    while (q--)
    {
        char type;
        int u, v;

        cin >> type >> u >> v;
        ll delta = type == '+' ? 1 : -1;

        int f2u = (ll)f[u] * f[u] % MOD, f2v = (ll)f[v] * f[v] % MOD;
        int f4u = (ll)f2u * f2u % MOD, f4v = (ll)f2v * f2v % MOD;

        w = (w - f2u - f2v) % MOD;

        sum3 = (sum3 - (ll)f[u] * f2u - (ll)f[v] * f2v) % MOD;
        sum4 = (sum4 - f4u - f4v) % MOD;
        f[u] += delta, f[v] += delta;

        f2u = (ll)f[u] * f[u] % MOD, f2v = (ll)f[v] * f[v] % MOD;
        f4u = (ll)f2u * f2u % MOD, f4v = (ll)f2v * f2v % MOD;

        sum3 = (sum3 + (ll)f[u] * f2u + (ll)f[v] * f2v) % MOD;
        sum4 = (sum4 + f4u + f4v) % MOD;

        if (sum3 < 0) sum3 += MOD;
        if (sum4 < 0) sum4 += MOD;

        w = (w + f2u + f2v) % MOD;
        if (w < 0) w += MOD;

        int d = ((ll)w * sum4 - (ll)sum3 * sum3) % MOD;
        if (d < 0) d += MOD;

        cout << w << ' ' << d << '\n';
    }

    return 0;
}