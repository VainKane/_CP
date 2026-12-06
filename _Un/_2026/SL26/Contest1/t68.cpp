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

int n;
string s;

vector<int> divs[N];

int pw[NMOD][N];
int hs[NMOD][N];

void Init()
{
    s = " " + s;
    REP(k, NMOD)
    {
        pw[k][0] = 1;
        FOR(i, 1, n)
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
        res.x[k] = 1LL * tmp * pw[k][n - l] % MODS[k];
    }

    return res;
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    cin >> n >> s;

    Init();
    FOR(i, 1, n) for (int j = 2 * i; j <= n; j += i) divs[j].push_back(i);

    int q; cin >> q;
    while (q--)
    {
        int l, r;
        cin >> l >> r;

        l++, r++;
        int k = r - l + 1;

        auto Check = [=]()
        {
            for (auto &d : divs[k]) if (GetHash(l, r - d) == GetHash(l + d, r)) return true;
            return false;
        };

        cout << Check();
    }

    return 0;
}