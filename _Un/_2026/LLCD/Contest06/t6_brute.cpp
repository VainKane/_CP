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

struct Point
{
    int x, y;
    
    void Input() { cin >> x >> y; }
    Point operator - (Point const other) const { return {x - other.x, y - other.y}; }
};

int n;
Point p[N];

void Eql(Point A, Point B, ll &a, ll &b, ll &c)
{
    Point u = B - A;
    Point n = {-u.y, u.x};

    a = n.x, b = n.y;
    c = -1LL * n.x * A.x - 1LL * n.y * A.y;
}

ll C2(int x) { return 1LL * x * (x - 1) / 2; }

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    cin >> n;
    FOR(i, 1, n) p[i].Input();

    ll res = 0;
    FOR(i, 1, n) FOR(j, i + 1, n)
    {
        ll a, b, c;
        Eql(p[i], p[j], a, b, c);

        int cnt1 = 0, cnt2 = 0;
        FOR(k, 1, n) if (k != i && k != j)
        {
            if (a * p[k].x + b * p[k].y + c > 0) cnt1++;
            else cnt2++;
        }

        res += C2(cnt1) * C2(cnt2);
    }

    cout << res;

    return 0;
}