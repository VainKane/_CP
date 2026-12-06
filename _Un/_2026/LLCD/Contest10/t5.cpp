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

int const N = 1009;

struct State { int x, y, d; };

int m, n;

char a[N][N];
int pre[N][N];

int dx[] = {-1, 0, 1, 0};
int dy[] = {0, 1, 0, -1};

int xs, ys, h, w;
int d[N][N][4];

bool Inside(int x, int y) { return 1 <= x && x <= m && 1 <= y && y <= n; }

int Get(int t, int b, int l, int r)
{
    if (t > b || l > r) return 0;
    return pre[b][r] - pre[t - 1][r] - pre[b][l - 1] + pre[t - 1][l - 1];
}

void Init()
{
    FOR(i, 1, m) FOR(j, 1, n) if (a[i][j] == 'R')
    {
        xs = i, ys = j;
        for (; a[i + h][j] == 'R'; h++);
        for (; a[i][j + w] == 'R'; w++);
        return;
    }
}

void BFS()
{
    memset(d, 0x3f, sizeof d);

    deque<State> q;
    REP(i, 4) q.push_front({xs, ys, i}), d[xs][ys][i] = 0;

    while (!q.empty())
    {
        int x = q.front().x, y = q.front().y, dir = q.front().d;
        q.pop_front();

        if (x == 1 || y == 1 || x + h - 1 == m || y + w - 1 == n)
        {
            cout << d[x][y][dir] + 1;
            exit(0);
        }

        int u = x + dx[dir], v = y + dy[dir];
        if (Inside(u, v) && Inside(u + h - 1, v + w - 1))
        {
            if (Get(u, u + h - 1, v, v + w - 1))
            {
                REP(i, 4) if (mini(d[x][y][i], d[x][y][dir] + 1)) q.push_back({x, y, i});
            }
            else if (mini(d[u][v][dir], d[x][y][dir])) q.push_front({u, v, dir});
        }
    }
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    cin >> m >> n;
    FOR(i, 1, m)
    {
        string s; cin >> s;
        FOR(j, 1, n)
        {
            a[i][j] = s[j - 1];
            pre[i][j] = pre[i - 1][j] + pre[i][j - 1] - pre[i - 1][j - 1] + (a[i][j] == '#');
        }
    }

    Init();
    BFS();
    cout << -1;

    return 0;
}