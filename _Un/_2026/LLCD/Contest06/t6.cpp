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

int const N = 2009;
int const oo = 1e9 + 9;

struct Point
{
    int x, y;
    
    Point(int _x = 0, int _y = 0) { x = _x, y = _y; }
    void Input() { cin >> x >> y; }

    Point operator - (Point const other) const { return {x - other.x, y - other.y}; }
    ll operator * (Point const other) const { return 1LL * x * other.y - 1LL * y * other.x; }
};

int n;
Point a[N];

ll C2(int x) { return 1LL * x * (x - 1) / 2; }

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    cin >> n;
    FOR(i, 1, n) a[i].Input();

    ll res = 0;
    FOR(i, 1, n)
    {
        vector<pair<Point, int>> v;
        FOR(j, 1, n) if (j != i) v.push_back({a[j], j});

        sort(all(v), [i](pair<Point, int> x, pair<Point, int> y)
        {
            Point A = x.F - a[i], B = y.F - a[i];
            auto Side = [](Point A) { return A.x < 0 || (A.x == 0 && A.y < 0); };

            bool sA = Side(A), sB = Side(B);
            if (sA != sB) return sA > sB;
            return A * B > 0;
        });

        int m = sz(v);
        v.insert(v.end(), all(v));

        int idx = 1;
        REP(j, m)
        {
            for (maxi(idx, j + 1); idx < sz(v) && (v[idx].F - v[j].F) * (v[idx].F - a[i]) < 0; idx++);
            if (i < v[j].S) res += C2(idx - j - 1) * C2(n - 2 - (idx - j - 1));
        }
    }

    cout << res;

    return 0;
}