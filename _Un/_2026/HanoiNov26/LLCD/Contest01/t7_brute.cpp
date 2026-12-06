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

int const N = 1009;

int n, m;
string s[N];

bool mark[MK(20)];

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    cin >> n;
    FOR(i, 1, n) cin >> s[i], maxi(m, sz(s[i]));

    FOR(i, 1, n) s[i] += string(m - sz(s[i]), '*');
    FOR(i, 1, n) FOR(j, i + 1, n)
    {
        int mask = 0;
        REP(k, m) if (s[i][k] != s[j][k]) mask ^= MK(k);
        mark[(MK(m) - 1) ^ mask] = true;
    }

    mark[0] = n > 1;
    REP(mask, MK(m)) if (mark[mask]) for (int s = mask; s; s = (s - 1) & mask) mark[s] = true;

    int res = 0;
    REP(mask, MK(m)) if (!mark[mask]) maxi(res, m - __builtin_popcount(mask));
    cout << res;

    return 0;
}