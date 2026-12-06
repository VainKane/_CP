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

int cnt[MK(24)];

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    int n; cin >> n;
    REP(haha, n)
    {
        string s; cin >> s;

        int mask = 0;
        for (auto &c : s) mask |= MK(c - 'a');
        cnt[mask]++;
    }

    REP(i, 24) REP(mask, MK(24)) if (BIT(i, mask)) cnt[mask] += cnt[mask ^ MK(i)];

    int res = 0;
    REP(mask, MK(24)) res = (res + 1LL * (n - cnt[mask]) * (n - cnt[mask])) % MOD;
    cout << res;

    return 0;
}