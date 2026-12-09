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
#define name "DSDAI"

using ll = long long;
using ii = pair<int, int>;

template <class T> bool maxi(T &x, T const &y) { return x < y ? x = y, 1 : 0; }
template <class T> bool mini(T &x, T const &y) { return x > y ? x = y, 1 : 0; }

int const N = 3e5 + 5;
int const MOD = 1e9 + 7;

void Add(int &x, int const &y)
{
    x += y;
    if (x >= MOD) x -= MOD;
}

int n, q;
int a[N], b[N];

namespace Sub1
{
    bool CheckSub() { return n <= 5000 && q <= 5000; }

    void Process()
    {
        while (q--)
        {
            int type, l, r, k;
            cin >> type >> l >> r;

            if (type < 5) cin >> k;

            if (type == 1) FOR(i, l, r) Add(a[i], k);
            if (type == 2) FOR(i, l, r) Add(b[i], k);
            if (type == 3) FOR(i, l, r) b[i] = (b[i] + (ll)k * a[i]) % MOD;
            if (type == 4)
            {
                int mn = *min_element(a + l, a + r + 1);
                FOR(i, l, r) if (a[i] == mn) Add(b[i], k);
            }
            
            if (type == 5)
            {
                int res = 0;
                FOR(i, l, r) Add(res, a[i]);
                cout << res << '\n';
            }

            if (type == 6)
            {
                int res = 0;
                FOR(i, l, r) Add(res, b[i]);
                cout << res << '\n';
            }
        }
    }
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    freopen(name".inp", "r", stdin);
    freopen(name".ans", "w", stdout);

    cin >> n >> q;
    FOR(i, 1, n) cin >> a[i];
    FOR(i ,1, n) cin >> b[i];

    if (Sub1::CheckSub()) return Sub1::Process(), 0;

    return 0;
}