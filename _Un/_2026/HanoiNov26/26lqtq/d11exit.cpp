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

int const N = 67;

int m, n;
char a[N][N];

int dx[] = {-1, 0, 1, 0};
int dy[] = {0, 1, 0, -1};

bool visited[N][N];

bool Inside(int x, int y) { return 1 <= x && x <= m && 1 <= y && y <= n; }

void BFS(int xs, int ys)
{
    if (a[xs][ys] == '#') return;

    queue<ii> q;
    q.push({xs, ys});

    memset(visited, false, sizeof visited);
    visited[xs][ys] = true;

    while (!q.empty())
    {
        int x = q.front().F, y = q.front().S;
        q.pop();

        REP(i, 4)
        {
            int u = x + dx[i], v = y + dy[i];
            if (visited[u][v] || !Inside(u, v) || a[u][v] == '#') continue;
        
            visited[u][v] = true;
            q.push({u, v});
        }
    }
}

bool Solve()
{
    FOR(i, 1, m) FOR(j, 1, n) if (a[i][j] == 'B') REP(d, 4)
    {
        int x = i + dx[d], y = j + dy[d];
        if (a[x][y] == 'G') return false;
        a[x][y] = '#';
    }

    BFS(m, n);
    FOR(i, 1, m) FOR(j, 1, n)
    {
        if (a[i][j] == 'G' && !visited[i][j]) return false;
        if (a[i][j] == 'B' && visited[i][j]) return false;
    }

    return true;
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    int t; cin >> t;
    while (t--)
    {
        cin >> m >> n;
        FOR(i, 1, m)
        {
            string s; cin >> s;
            FOR(j, 1, n) a[i][j] = s[j - 1];
        }

        cout << (Solve() ? "Yes\n" : "No\n");        
    }

    return 0;
}