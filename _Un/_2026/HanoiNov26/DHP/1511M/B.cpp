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

int const N = 404;
int const MOD = 17082003;

void Add(int &x, int const &y)
{
    x += y;
    if (x >= MOD) x -= MOD;
}

int m, n;
char a[N][N];

int dx[] = {0, 1, 0, -1};
int dy[] = {1, 0, -1, 0};

int dp[N][N][N];

int Solve(int x, int y, int u, int v)
{
    if (abs(x - u) + abs(y - v) <= 1) return 1;

    int &res = dp[x][y][u];
    if (res != -1) return res;

    res = 0;
    REP(i, 2) FOR(j, 2, 3)
    {
        int x1 = x + dx[i], y1 = y + dy[i];
        int u1 = u + dx[j], v1 = v + dy[j];

        if (x1 > u1 || y1 > v1) continue;
        if (a[x1][y1] == a[u1][v1]) Add(res, Solve(x1, y1, u1, v1));
    }

    return res;
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    cin >> m >> n;
    FOR(i, 1, m)
    {
        string s; cin >> s;
        FOR(j, 1, n) a[i][j] = s[j - 1];
    }

    if (a[1][1] != a[m][n]) return !(cout << 0);

    memset(dp, -1, sizeof dp);
    cout << Solve(1, 1, m, n);

    return 0;
}