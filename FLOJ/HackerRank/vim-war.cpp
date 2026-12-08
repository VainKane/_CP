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

int const N = 1e5 + 5;
int const MOD = 1e9 + 7;

void Add(int &x, int const &y)
{
    x += y;
    if (x >= MOD) x -= MOD;
    if (x < 0) x += MOD;
}

int n, m;
int cnt[MK(20)];
int pw[N];

int ReadMask()
{
    string s; cin >> s;
    int mask = 0;
    REP(i, m) if (s[i] == '1') mask ^= MK(i);
    return mask;
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    cin >> n >> m;

    pw[0] = 1;
    FOR(i, 1, n)
    {
        cnt[ReadMask()]++;
        pw[i] = pw[i - 1] * 2 % MOD;
    }
    
    int req = ReadMask();

    REP(i, m) REP(mask, MK(m)) if (BIT(i, mask)) cnt[mask] += cnt[mask ^ MK(i)];

    int res = 0;
    REP(mask, MK(m)) if ((mask & req) == mask)
        Add(res, (__builtin_parity(mask) ? -1 : 1) * (pw[cnt[req ^ mask]] - 1));

    cout << res;

    return 0;
}