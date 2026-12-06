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

int const N = 3009;
int const MOD = 1e9 + 7;

int PowMod(int a, int b)
{
    int res = 1;

    while (b)
    {
        if (b & 1) res = 1LL * res * a % MOD;
        a = 1LL * a * a % MOD;
        b >>= 1;
    }

    return res;
}

void Add(int &x, int const &y, int delta)
{
    x += delta * y;
    if (x < 0) x += MOD;
    if (x > MOD) x -= MOD;
}

struct Point
{
    int x, y;

    void Input() { cin >> x >> y; }
    Point operator - (Point const other) { return {x - other.x, y - other.y}; }
    ll operator * (Point const other) const { return 1LL * x * other.y - 1LL * y * other.x; }
};

int n;
Point a[N];

int preX[2 * N], preY[2 * N];
int inv2 = PowMod(2, MOD - 2);

int sX, sY;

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
    FOR(i, 1, n) a[i].Input(), sX += a[i].x, sY += a[i].y;

    int res = 0;
    FOR(i, 1, n)
    {
        vector<pair<Point, int>> v;
        FOR(j, 1, n) if (i != j) v.push_back({a[j], j});

        sort(all(v), [i](pair<Point, int> X, pair<Point, int> Y)
        {
            Point A = X.F - a[i], B = Y.F - a[i];
            auto Side = [](Point A) { return A.x < 0 || (A.x == 0 && A.y < 0); };

            bool sA = Side(A), sB = Side(B);
            if (sA != sB) return sA > sB;

            return A * B ? A * B > 0 : Dist(X.F, a[i]) < Dist(Y.F, a[i]);
        });

        // cout << "center: " << a[i].x << ' ' << a[i].y << '\n';
        // for (auto &p : v) cout << p.x << ' ' << p.y << " | ";
        // cout << '\n';

        int m = sz(v);
        v.insert(v.end(), all(v));

        FOR(i, 1, 2 * m)
        {
            preX[i] = (preX[i - 1] + v[i - 1].F.x) % MOD;
            preY[i] = (preY[i - 1] + v[i - 1].F.y) % MOD;
        }

        int idx = 1;
        REP(j, m)
        {
            int tmp = res;
            for (maxi(idx, j + 1); idx < sz(v) && (v[idx].F - a[i]) * (v[j].F - a[i]) >= 0; idx++);

            int tmpX = v[j].F.x - a[i].x;
            int tmpY = v[j].F.y - a[i].y;
            int cnt = idx - j - 1;

            int sumX = preX[idx] - preX[j + 1];
            int sumY = preY[idx] - preY[j + 1];

            res = (res - 1LL * tmpX * sumY + 1LL * tmpY * sumX) % MOD;
            res = (res - 1LL * a[i].x * tmpY % MOD * cnt) % MOD;
            res = (res + 1LL * a[i].y * tmpX % MOD * cnt) % MOD;

            sumX = sX - a[i].x - v[j].F.x - sumX;
            sumY = sY - a[i].y - v[j].F.y - sumY;
            cnt = n - 2 - cnt;

            res = (res + 1LL * tmpX * sumY - 1LL * tmpY * sumX) % MOD;
            res = (res + 1LL * a[i].x * tmpY % MOD * cnt) % MOD;
            res = (res - 1LL * a[i].y * tmpX % MOD * cnt) % MOD;
        }
    }

    cout << 1LL * (res + MOD) % MOD;

    return 0;
}