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
#define name "d9corelink"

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

    // int const oo = 1e9;

    // int n = 2e5;

    // set<int> s;
    // while (sz(s) < n) s.insert(Rand(1, oo));

    // cout << n << '\n';
    // for (auto &x : s) cout << x << ' ';

    int const lim = 10;
    int const oo = 4;

    int n = Rand(3, lim);
    int m = Rand(n - 1, lim);
    int k = Rand(2, n);

    cout << n << ' ' << m << ' ' << k << '\n';
    FOR(i, 2, n) cout << Rand(1, i - 1) << ' ' << i << ' ' << Rand(1, oo) << '\n';
    FOR(i, 1, m - n + 1) cout << Rand(1, n) << ' ' << Rand(1, n) << ' ' << Rand(1, oo) << '\n';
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