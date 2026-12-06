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
int const oo = 1e9 + 9;

int n;
pair<double, double> a[N];

double Dist(pair<double, double> A, pair<double, double> B)
{
    double a = A.F - B.F, b = A.S - B.S;
    return sqrt(a * a + b * b);
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    while (cin >> n)
    {
        if (!n) return 0;
        FOR(i, 1, n) cin >> a[i].F >> a[i].S;

        sort(a + 1, a + n + 1);

        set<pair<double, double>> s;
        double d = oo;

        pair<double, double> A, B;

        int j = 1;
        FOR(i, 1, n)
        {
            for (; a[j].F < a[i].F - d; j++) s.erase({a[j].S, a[j].F});
            for (auto it = s.upper_bound({a[i].S - d, -oo}); it != s.end() && it->F < a[i].S + d; it++) if (mini(d, Dist({it->S, it->F}, a[i])))
                A = {it->S, it->F}, B = a[i];

            s.insert({a[i].S, a[i].F});
        }

        cout << fixed << setprecision(2) << A.F << ' ' << A.S << ' ' << B.F << ' ' << B.S << '\n';
    }

    return 0;
}