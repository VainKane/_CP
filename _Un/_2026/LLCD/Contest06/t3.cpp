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

struct Point
{
    int x, y;
    void Input() { cin >> x >> y; }

    bool operator < (Point const other) const
    {
        if (x != other.x) return x < other.x;
        return y < other.y;
    }

    ll operator * (Point const other) const { return 1LL * x * other.y - 1LL * y * other.x; }
    Point operator - (Point const other) const { return {x - other.x, y - other.y}; } 
};

int n;
Point a[N];

double Dist(Point A, Point B)
{
    Point p = B - A;
    return sqrt(1LL * p.x * p.x + 1LL * p.y * p.y);
}

vector<Point> Graham()
{
    FOR(i, 2, n) if (a[i].y < a[1].y || (a[i].y == a[1].y && a[i].x < a[1].x)) swap(a[i], a[1]);
    sort(a + 2, a + n + 1, [](Point A, Point B)
    {
        ll c = (A - a[1]) * (B - a[1]);
        if (c) return c > 0;
        return A < B;
    });

    vector<Point> v;
    FOR(i, 1, n)
    {
        while (sz(v) > 1 && (v.back() - v[sz(v) - 2]) * (a[i] - v[sz(v) - 2]) <= 0) v.pop_back();
        v.push_back(a[i]);
    }

    v.push_back(v[0]);
    return v;
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    cin >> n;
    FOR(i, 1, n) a[i].Input();

    vector<Point> v = Graham();

    ll s = 0;
    double p = 0;

    FOR(i, 1, sz(v) - 1) s += v[i - 1] * v[i], p += Dist(v[i], v[i - 1]);

    cout << fixed << setprecision(6) << p << '\n';
    cout << s / 2 << '.' <<((s & 1) ? 5 : 0) << "00000";

    return 0;
}