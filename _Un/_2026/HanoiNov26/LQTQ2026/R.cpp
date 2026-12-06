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

int const MOD = 998244353;

int PowMod(int a, int b)
{
    int res = 1;

    while (b)
    {
        if (b & 1) res = 1LL * res * a % MOD;
        a = 1LL * a * a % MOD;
        b >>= 1;
    }

    return res;
}

void Add(int &x, int const &y)
{
    x += y;
    if (x >= MOD) x -= MOD;
}

ll n;
int inv2 = PowMod(2, MOD - 2);

ll Get(ll x) { return x * (x + 1) % MOD * inv2 % MOD; }
ll Get(ll l, ll r) { return (Get(r) - Get(l - 1) + MOD) % MOD; }

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    cin >> n;

    int res = 0;
    FOR(i, 1, n)
    {
        res = (res + 1LL * i * (n - i)) % MOD;
 
        if (n % i == 0) continue;
        int q = n % i - 1;

        int x = n / i;
        res = (res + 1LL * x * Get(q)) % MOD;

        // int p = i - 1 - q;
        // res = (res + 1LL * x * (Get()))
    }

    cout << res;

    return 0;
}