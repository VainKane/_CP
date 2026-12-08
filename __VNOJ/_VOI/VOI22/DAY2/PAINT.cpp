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
#define name "PAINT"

using ll = long long;
using ii = pair<int, int>;

template <class T> bool maxi(T &x, T const &y) { return x < y ? x = y, 1 : 0; }
template <class T> bool mini(T &x, T const &y) { return x > y ? x = y, 1 : 0; }

int const N = 1e5 + 5;
ll const oo = 1e18 + 3;

struct Point
{
    int x, y;
    void Input() { cin >> x >> y; }

    Point operator - (Point const other) const { return {x - other.x, y - other.y}; }
    ll operator * (Point const other) const { return (ll)x * other.y - (ll)y * other.x; }
};

int w, h, n, m, q;
Point a[N][6];

namespace Sub2
{
    bool CheckSub() { return true; }

    ll s[N], sChild[N];
    int sz[N];

    bool Child(Point x, int i)
    {
        ll sum = 0;
        REP(j, sz[i]) sum += abs((a[i][j] - x) * (a[i][j + 1] - x));
        return sum == s[i];
    }

    void Process()
    {
        FOR(i, 1, n) sz[i] = m;
        sz[++n] = 4;

        a[n][0] = {w, h}, a[n][1] = {w, 0}, a[n][2] = {0, 0}, a[n][3] = {0, h};

        FOR(i, 1, n)
        {
            a[i][sz[i]] = a[i][0];
            REP(j, sz[i]) s[i] += a[i][j + 1] * a[i][j];
        }

        FOR(i, 1, n)
        {
            pair<ll, int> idx = {oo, 0};
            FOR(j, 1, n) if (j != i)
            {
                auto Check = [=]()
                {
                    REP(k, sz[i]) if (!Child(a[i][k], j)) return false;
                    return true;
                };

                if (Check()) mini(idx, {s[j], j});
            }

            if (idx.F != oo) sChild[idx.S] += s[i];
        }

        while (q--)
        {
            Point x; x.Input();

            pair<ll, int> idx = {oo, 0};
            FOR(i, 1, n) if (Child(x, i)) mini(idx, {s[i], i});

            ll res = idx.F - sChild[idx.S];
            cout << res / 2 << (res & 1 ? ".5\n" : ".0\n");
        }
    }
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    freopen(name".inp", "r", stdin);
    freopen(name".out", "w", stdout);

    cin >> w >> h >> n >> m >> q;
    FOR(i, 1, n) REP(j, m) a[i][j].Input();

    if (Sub2::CheckSub()) return Sub2::Process(), 0;

    return 0;
}