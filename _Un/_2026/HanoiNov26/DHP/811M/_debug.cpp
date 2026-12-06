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
#define name "B"

using ll = long long;
using ii = pair<int, int>;

template <class T> bool maxi(T &x, T const &y) { return x < y ? x = y, 1 : 0; }
template <class T> bool mini(T &x, T const &y) { return x > y ? x = y, 1 : 0; }

mt19937_64 rd(time(0));
ll Rand(ll l, ll r) { return l + rd() * 1LL * rd() % (r - l + 1); }

int const ntest = 1e4;

void GenTest()
{
    ofstream cout(name".inp");

    int const lim = 5;
    int const oo = 3;

    int m = Rand(3, lim), n = Rand(3, lim);
    int q = Rand(1, 1);

    cout << m << ' ' << n << ' ' << q << '\n';
    FOR(i, 1, m) FOR(j, 1, n) cout << Rand(1, oo) << " \n"[j == n];
    while (q--)
    {
        int x1 = Rand(1, m - 1), y1 = Rand(1, n - 1);
        cout << x1 << ' ' << Rand(x1 + 1, m) << ' ' << y1 << ' ' << Rand(y1 + 1, n) << '\n';
    }
}

int main()
{
    FOR(i, 1, ntest)
    {
        GenTest();
        system("./"name".exe <"name".inp> "name".out");
        system("./"name"_brute.exe <"name".inp> "name".ans");

        if (system("diff "name".out "name".ans") != 0)
        {
            cout << "Test: " << i << " WRONG!\n";
            return 0;
        }

        cout << "Test: " << i << " CORRECT!\n";
    }

    return 0;
}