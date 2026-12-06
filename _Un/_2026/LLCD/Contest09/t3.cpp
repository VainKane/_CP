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

int const N = 2e6 + 5;
int const BASE = 256;
int const NMOD = 2;
int const MODS[] = {(int)1e9 + 2277, (int)1e9 + 5277};

struct Hash
{
    int x[NMOD];

    Hash() { memset(x, 0, sizeof x); }

    bool operator == (Hash const other) const
    {
        REP(k, NMOD) if (x[k] != other.x[k]) return false;
        return true;
    }
};

string s;
int n;
int pw[NMOD][N], hs[NMOD][N];

void Init()
{
    n = sz(s);
    s += s; s = " " + s;

    REP(k, NMOD)
    {
        pw[k][0] = 1;
        FOR(i, 1, 2 * n)
        {
            pw[k][i] = 1LL * pw[k][i - 1] * BASE % MODS[k];
            hs[k][i] = (hs[k][i - 1] + 1LL * pw[k][i - 1] * s[i]) % MODS[k];
        }
    }
}

Hash GetHash(int l, int r)
{
    Hash res;
    REP(k, NMOD)
    {
        int tmp = hs[k][r] - hs[k][l - 1];
        if (tmp < 0) tmp += MODS[k];
        res.x[k] = 1LL * tmp * pw[k][2 * n - l] % MODS[k];
    }

    return res;
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    cin >> s;
    Init();

    int idx = 1;
    FOR(i, 1, n)
    {
        int l = 1, r = n - 1;
        int pos = 0;

        while (l <= r)
        {
            int mid = l + r >> 1;
            if (GetHash(i, i + mid - 1) == GetHash(idx, idx + mid - 1)) pos = mid, l = mid + 1;
            else r = mid - 1;
        }

        if (s[i + pos] < s[idx + pos]) idx = i;
    }

    REP(i, n) cout << s[i + idx];

    return 0;
}