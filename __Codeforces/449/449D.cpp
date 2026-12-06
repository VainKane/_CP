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

int const N = 1e6 + 5;
int const MOD = 1e9 + 7;

void Add(int &x, int const &y, int delta)
{
    x += y * delta;
    if (x < 0) x += MOD;
    if (x >= MOD) x -= MOD;
}

int n;
int pw[N];
int cnt[MK(20)];

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    cin >> n;

    pw[0] = 1;
    FOR(i, 1, n)
    {
        pw[i] = pw[i - 1] * 2 % MOD;
        int x; cin >> x;
        cnt[x]++;
    }

    REP(i, 20) REP(mask, MK(20)) if (BIT(i, mask)) cnt[mask ^ MK(i)] += cnt[mask];

    int res = 0;
    REP(mask, MK(20)) Add(res, pw[cnt[mask]] - 1, __builtin_parity(mask) ? -1 : 1);
    cout << res;

    return 0;
}