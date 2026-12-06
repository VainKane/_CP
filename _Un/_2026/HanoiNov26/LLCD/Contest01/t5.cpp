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

int const N = 77;
int const MOD = 1e9 + 7;

int n;
int cnt[N];

vector<int> primes;
int pMask[N];

int dp[N][MK(19)];
int pw[(int)1e5 + 5];

bool Prime(int x)
{
    FOR(i, 2, sqrt(x)) if (x % i == 0) return false;
    return x > 1;
}

void Init()
{
    FOR(i, 1, 70)
    {
        if (Prime(i)) primes.push_back(i);
        int x = i;
        REP(j, sz(primes)) while (x % primes[j] == 0) pMask[i] ^= MK(j), x /= primes[j];
    }

    pw[0] = 1;
    FOR(i, 1, n) pw[i] = 2 * pw[i - 1] % MOD;
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    cin >> n;
    FOR(i, 1, n)
    {
        int x; cin >> x;
        cnt[x]++;
    }

    Init();

    dp[0][0] = 1;
    FOR(i, 1, 70) REP(mask, MK(sz(primes)))
    {
        if (!cnt[i]) dp[i][mask] = dp[i - 1][mask];
        else dp[i][mask] = (1LL * pw[cnt[i] - 1] * (dp[i - 1][mask] + dp[i - 1][mask ^ pMask[i]])) % MOD;
    }

    cout << (dp[70][0] - 1 + MOD) % MOD;

    return 0;
}