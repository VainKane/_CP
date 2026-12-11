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
#define name "TTTNTV"

using ll = long long;
using ii = pair<int, int>;

template <class T> bool maxi(T &x, T const &y) { return x < y ? x = y, 1 : 0; }
template <class T> bool mini(T &x, T const &y) { return x > y ? x = y, 1 : 0; }

int const N = 5009;

int n;
int a[N];

namespace Sub1
{
    bool CheckSub()
    {
        FOR(i, 1, n - 1) if (a[i] > a[i + 1]) return false;
        return true;
    }

    void Process()
    {
        vector<int> b;
        FOR(i, 1, n) b.push_back(a[i]);

        bool turn = 0;
        while (sz(b) > 1)
        {
            if (turn == 0)
            {
                reverse(all(b));
                b.resize((sz(b) + 1) / 2);
                reverse(all(b));
            }
            else b.resize((sz(b) + 1) / 2);
            turn ^= 1;
        }

        cout << b[0];
    }
}

namespace Sub2
{
    bool CheckSub() { return true; }

    int const N = 2009;
    int dp[N][N][2];

    void Process()
    {
        FORD(l, n, 1) FOR(r, l, n) REP(t, 2)
        {
        }
    }
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    freopen(name".inp", "r", stdin);
    freopen(name".out", "w", stdout);

    cin >> n;
    FOR(i, 1, n) cin >> a[i];

    if (Sub1::CheckSub()) return Sub1::Process(), 0;
    if (Sub2::CheckSub()) return Sub2::Process(), 0;

    return 0;
}
