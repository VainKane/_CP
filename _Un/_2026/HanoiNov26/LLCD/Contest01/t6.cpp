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

int const N = 15;
int const M = 1e6 + 5;
int const oo = 1e9 + 9;

int n, m;
int a[N];

bool prime[M];
vector<int> primes = {-oo};

int sMask[MK(N)];
int dp[2][MK(N)];

void Sieve()
{
    memset(prime, true, sizeof prime);
    prime[0] = prime[1] = false;
    FOR(i, 2, sqrt(1e6)) if (prime[i]) for (int j = i * i; j <= 1e6; j += i) prime[j] = false;

    FOR(i, 2, 1e6) if (prime[i]) primes.push_back(i);
    primes.push_back(1e6 + 3);
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    Sieve();

    cin >> n >> m;
    REP(i, n)
    {
        cin >> a[i];
        int p1 = primes[lower_bound(all(primes), a[i]) - primes.begin() - 1];
        int p2 = *upper_bound(all(primes), a[i]);
        a[i] = min(a[i] - p1, p2 - a[i]);
    }

    FOR(mask, 1, MK(n) - 1) sMask[mask] = sMask[mask ^ mask & -mask] + a[__builtin_ctz(mask)];

    bool cur = 1;
    memset(dp[cur], 0x3f, sizeof dp[cur]);
    dp[cur][0] = 0;

    FOR(i, 1, m)
    {
        cur ^= 1;
        memset(dp[cur], 0x3f, sizeof dp[cur]);

        REP(mask, MK(n)) if (__builtin_popcount(mask) >= i) for (int s = mask; s; s = (s - 1) & mask)
            mini(dp[cur][mask], max(dp[cur ^ 1][mask ^ s], sMask[s]));
    }

    cout << dp[cur][MK(n) - 1];

    return 0;
}