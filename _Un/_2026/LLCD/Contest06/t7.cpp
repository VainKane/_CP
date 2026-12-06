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

int const N = 306;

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

int n;
Point a[N];

int cnt[N][N];
int res[N];

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    cin >> n;
    FOR(i, 1, n) a[i].Input();

    sort(a + 1, a + n + 1);

    FOR(l, 1, n) FOR(k, l + 1, n) FOR(r, k + 1, n)
        cnt[l][r] += (a[r] - a[k]) * (a[l] - a[k]) >= 0;

    FOR(l, 1, n) FOR(k, l + 1, n) FOR(r, k + 1, n)
    {
        bool delta = (a[r] - a[k]) * (a[l] - a[k]) >= 0;
        res[abs(cnt[l][k] + cnt[k][r] - cnt[l][r]) - delta]++;
    }
   
    REP(i, n - 2) cout << res[i] << '\n';

    return 0;
}