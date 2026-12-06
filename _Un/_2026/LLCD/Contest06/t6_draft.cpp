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

        Point haha(a[i].x, oo);

        bool lmao = false;
        for (auto &p : v) if ((p.F - a[i]) * (p.F - haha) > 0)
        {
            lmao = true;
            break;
        }

        sort(all(v), [=](pair<Point, int> x, pair<Point, int> y)
        {
            Point A = x.F, B = y.F;
            ll c1 = (A - a[i]) * (A - haha), c2 = (B - a[i]) * (B - haha);

            if (lmao)
            {
                if (A.x == a[i].x)
                {
                    if (A.y >= a[i].y) return true;
                    return c2 < 0;
                }

                if (B.x == a[i].x)
                {
                    if (B.y >= a[i].y) return false;
                    return c1 > 0;
                }
            }

            if (c1 > 0 && c2 < 0) return true;
            if (c1 < 0 && c2 > 0) return false;
            
            return (A - a[i]) * (B - a[i]) > 0;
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