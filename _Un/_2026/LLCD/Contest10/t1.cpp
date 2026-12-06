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

int const N = 109;
int const oo = 1e9 + 9;

struct State { int x, y, d; };

int x, y, k, m;
bool visited[N][N][N];

void BFS()
{
    queue<State> q;
    q.push({0, 0, 0});
    visited[0][0][0] = true;

    auto Push = [&q](int x, int y, int d)
    {
        if (d > k || visited[x][y][d]) return;
        visited[x][y][d] = true, q.push({x, y, d});
    };

    while (!q.empty())
    {
        int a = q.front().x, b = q.front().y, d = q.front().d;
        q.pop();

        Push(x, b, d + 1), Push(a, y, d + 1);
        Push(0, b, d + 1), Push(a, 0, d + 1);

        int k = min(a, y - b);
        Push(a - k, b + k, d + 1);

        k = min(x - a, b);
        Push(a + k, b - k, d + 1);
    }
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    cin >> x >> y >> k >> m;

    BFS();

    int res = oo;
    FOR(i, 0, x) FOR(j, 0, y) if (visited[i][j][k]) mini(res, abs(i + j - m));
    cout << res;

    return 0;
}