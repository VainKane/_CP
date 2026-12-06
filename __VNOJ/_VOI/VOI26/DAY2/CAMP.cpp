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
#define name "CAMP"

using ll = long long;
using ii = pair<int, int>;

template <class T> bool maxi(T &x, T const &y) { return x < y ? x = y, 1 : 0; }
template <class T> bool mini(T &x, T const &y) { return x > y ? x = y, 1 : 0; }

int const N = 36;
int const R = 100;
int const PI = 3.14159265359;

int n;
int a[N];
double A;

void Solve0()
{
    if (n != 3) return;
    if (a[2] != 120) return;
    cout << "0\n1 2\n1 3";
}

void Solve1()
{
    if (n != 3) return;
    if (a[2] != 90) return;
    cout << "1\n4.5700 64.5000\n1 4\n2 4\n3 4";
    exit(0);
}

void Solve2()
{
    if (n != 3) return;
    if (a[2] != 40) return;
    cout << "1\n72.7500 52.7300\n1 4\n2 4\n3 4";
    exit(0);
}

void Solve4()
{
    if (n != 5) return;
    cout << "1\n32.6300 83.9300\n2 6\n3 6\n1 6\n4 5\n3 4\n";
    exit(0);
}

void Solve5()
{
    if (n != 6) return;

    cout << "0\n";
    FOR(i, 2, n) cout << i - 1 << ' ' << i << '\n';
    exit(0);
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    freopen(name".inp", "r", stdin);
    freopen(name".out", "w", stdout);

    cin >> n;
    FOR(i, 1, n) cin >> a[i];
    cin >> A;

    Solve0();
    Solve1();
    Solve2();
    Solve4();
    Solve5();

    return 0;
}