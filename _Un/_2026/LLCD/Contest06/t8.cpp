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
ll const oo = 1e18 + 9;
int const inf = 1e9 + 9;

struct Point
{
    int x, y;

    Point(int _x = 0, int _y = 0) { x = _x, y = _y; }
    bool operator < (Point const other) const
    {
        if (x != other.x) return x < other.x;
        return y < other.y;
    }

    Point operator - (Point const other) const { return {x - other.x, y - other.y}; }
};

int n, m;
Point a[N], b[N];

ll Dist(Point A, Point B)
{
    Point u = B - A;
    return 1LL * u.x * u.x + 1LL * u.y * u.y;
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    cin >> n;

    int pre = 0, x;
    FOR(i, 1, n) cin >> x, a[i].x = a[i - 1].x + x;
    FOR(i, 1, n) cin >> a[i].y;

    sort(a + 1, a + n + 1);

    set<Point> s;
    ll res = oo;

    int j = 1;
    FOR(i, 1, n)
    {
        int d = ceil(sqrt(res));
        for (; a[j].x < a[i].x - d; j++) s.erase(Point(a[j].y, a[j].x));

        for (auto it = s.lower_bound({max(-inf, a[i].y - d), -inf}); it != s.end() && it->x < a[i].y + d; it++)
            mini(res, Dist({it->y, it->x}, a[i]));

        s.insert(Point(a[i].y, a[i].x));
    }

    cout << res;

    return 0;
}