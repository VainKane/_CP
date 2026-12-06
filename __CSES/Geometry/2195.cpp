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

int const N = 2e5 + 5;

struct Point
{
    int x, y;

    void Input() { cin >> x >> y; }

    bool operator < (Point const other) const
    {
        if (x != other.x) return x < other.x;
        return y < other.y;
    }

    Point operator - (Point const other) const { return {x - other.x, y - other.y}; }
    ll operator * (Point const other) const { return 1LL * x * other.y - 1LL * y * other.x; }
};

int n, m;
Point a[N], b[N];

void MChain()
{
    sort(a + 1, a + n + 1);

    b[m = 1] = a[1];
    FOR(i, 2, n)
    {
        while (m > 1 && (b[m] - b[m - 1]) * (a[i] - b[m - 1]) > 0) m--;
        b[++m] = a[i];
    }

    FORD(i, n - 1, 1)
    {
        while (m > 1 && (b[m] - b[m - 1]) * (a[i] - b[m - 1]) > 0) m--;
        b[++m] = a[i];
    }

    m -= n > 1;
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    cin >> n;
    FOR(i, 1, n) a[i].Input();

    MChain();

    cout << m << '\n';
    FOR(i, 1, m) cout << b[i].x << ' ' << b[i].y << '\n';

    return 0;
}