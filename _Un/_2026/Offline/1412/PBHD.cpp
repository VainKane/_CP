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
#define name "PBHD"

using ll = long long;
using ii = pair<int, int>;

template <class T> bool maxi(T &x, T const &y) { return x < y ? x = y, 1 : 0; }
template <class T> bool mini(T &x, T const &y) { return x > y ? x = y, 1 : 0; }

int const N = 4e5 + 5;

int sub, n, q;

int a[N];
int tq[N], lq[N], rq[N];

namespace Sub1
{
    bool CheckSub() { return sub == 1; }

    int hs = 0;

    void Process()
    {
        while (q--)
        {
            int t, l, r;
            cin >> t >> l;
            if (t != 3) cin >> r;

            l ^= hs, r ^= hs;

            if (t == 1) a[l] = r;
            if (t == 2) FORD(i, r, l + 1) a[i] = max(a[i - 1], a[i]);
            if (t == 3) cout << (hs = a[l]) << '\n';
        }
    }
}

namespace Sub2
{
    bool CheckSub() { return sub == 2; }

    int const LOG = 20;

    int up[LOG][N];

    void Build()
    {
        FOR(i, 1, n) up[0][i] = a[i];
        FOR(j, 1, 31 - __builtin_clz(n)) FOR(i, 1, n - MK(j) + 1)
            up[j][i] = max(up[j - 1][i], up[j - 1][i + MK(j - 1)]);
    }

    int Get(int l, int r)
    {
        int k = 31 - __builtin_clz(r - l + 1);
        return max(up[k][l], up[k][r - MK(k) + 1]);
    }

    void Process()
    {
        int cnt = 0, hs = 0;
        Build();

        while (q--)
        {
            int t, l, r;
            cin >> t >> l;
            if (t != 3) cin >> r;

            l ^= hs, r ^ hs;
            cnt += t == 2;

            if (t == 3) cout << (hs = Get(max(1, l - cnt), l)) << '\n';
        }
    }
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    freopen(name".inp", "r", stdin);
    freopen(name".out", "w", stdout);

    cin >> sub >> n >> q;
    FOR(i, 1, n) cin >> a[i];

    if (Sub1::CheckSub()) return Sub1::Process(), 0;
    if (Sub2::CheckSub()) return Sub2::Process(), 0;

    return 0;
}
