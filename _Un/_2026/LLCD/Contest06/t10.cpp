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

int const N = 2509;
int const oo = 1e9 + 9;

struct Point
{
    int x, y;

    Point (int _x = 0, int _y = 0) { x = _x, y = _y; }
    void Input() { cin >> x >> y; }

    Point operator - (Point const other) const { return {x - other.x, y - other.y}; }
    ll operator * (Point const other) const { return 1LL * x * other.y - 1LL * y * other.x; }
};

int n;
Point a[N];

ll C3(int x) { return 1LL * x * (x - 1) * (x - 2) / 6; }
ll C4(int x) { return 1LL * x * (x - 1) * (x - 2) * (x - 3) / 24; }

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    cin >> n;
    FOR(i, 1, n) a[i].Input();

    ll res = 0;
    FOR(i, 1, n)
    {
        vector<Point> v;
        FOR(j, 1, n) if (i != j) v.push_back(a[j]);

        sort(all(v), [=](Point X, Point Y)
        {
            Point A = X - a[i], B = Y - a[i];
            auto Side = [](Point A) { return A.x < 0 || (A.x == 0 && A.y < 0); };
       
            bool sA = Side(A), sB = Side(B);
            if (sA != sB) return sA > sB;
            return A * B > 0;
        });

        int m = sz(v);
        v.insert(v.end(), all(v));

        ll cnt = 0;
        int idx = 1;

        REP(j, m)
        {
            for (maxi(idx, j + 1); idx < sz(v) && (v[idx] - a[i]) * (v[idx] - v[j]) > 0; idx++);
            cnt += C3(idx - j - 1);
        }

        res += C4(n - 1) - cnt;
    }

    cout << res;

    return 0;
}