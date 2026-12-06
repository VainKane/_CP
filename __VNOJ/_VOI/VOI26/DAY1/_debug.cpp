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
#define name "LIGHT"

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

    int const lim = 666;
    
    int n = Rand(1, lim);
    cout << n << " 1 1 1\n";
    FOR(i, 1, n) cout << Rand(0, 2) << ' ';
    cout << '\n';
    int l = Rand(1, n);
    cout << l << ' ' << Rand(l, n) << '\n';

    // int const lim = 1000;
    // int const oo = 1e9;

    // int n = Rand(100, lim), q = Rand(1, lim);

    // cout << n << ' ' << q << '\n';
    // FOR(i, 1, n) cout << Rand(1, 100) << ' ';
    // cout << '\n';
    // FOR(i, 1, n) cout << Rand(1, 1) << ' ';
    // cout << '\n';

    // while (q--) cout << "1 " << Rand(1, oo) << ' ' << Rand(1, n / 100) << ' ' << Rand(1, n) << '\n';
}

int main()
{
    FOR(i, 1, ntest)
    {
        GenTest();
        system("./"name".exe");
        system("./"name"_brute.exe");

        if (system("diff "name".out "name".ans") != 0)
        {
            cout << "Test: " << i << " WRONG!\n";
            return 0;
        }

        cout << "Test: " << i << " CORRECT!\n";
    }

    return 0;
}