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
#define name "LIGHT"

using ll = long long;
using ii = pair<int, int>;

template <class T> bool maxi(T &x, T const &y) { return x < y ? x = y, 1 : 0; }
template <class T> bool mini(T &x, T const &y) { return x > y ? x = y, 1 : 0; }

int const N = 700;

int n, q, x, y;
int a[N];

namespace Sub1
{
    bool CheckSub() { return x == 1 && y == 1 && q == 1; }

    void Process()
    {
        int l, r;
        cin >> l >> r;

        int cnt1 = 0, cnt2 = 0;
        FOR(i, l, r) cnt1 += a[i] == 1, cnt2 += a[i] == 2;

        if (cnt2 < cnt1) swap(cnt1, cnt2);
        int x = 2 * cnt2 + cnt1;

        if (x % 3) cout << -1;
        else cout << x / 3;
    }
}

namespace Sub2
{
    bool CheckSub() { return true; }

    int d[N][N];
    int cnt1[N], cnt2[N];

    void BFS(int c1s, int c2s, int cnt)
    {
        memset(d, -1, sizeof d);

        queue<ii> q;
        q.push({c1s, c2s});

        d[c1s][c2s] = 0;

        while (!q.empty())
        {
            int c1 = q.front().F, c2 = q.front().S, c0 = cnt - c1 - c2;
            q.pop();

            FOR(a, 0, min(c1, x)) FOR(b, 0, min(c2, x - a))
            FOR(u, 0, min(c1 - a, y)) FOR(v, 0, min(c2 - b, y - u))
            {
                int c = x - a - b, p = y - u - v;

                int cc1 = c1 - a - u + c + v;
                int cc2 = c2 - b - v + a + p;

                if (c + p > c0 || d[cc1][cc2] != -1) continue;

                d[cc1][cc2] = d[c1][c2] + 1;
                q.push({cc1, cc2});
            }
        }
    }

    void Process()
    {
        FOR(i, 1, n)
        {
            cnt1[i] = cnt1[i - 1] + (a[i] == 1);
            cnt2[i] = cnt2[i - 1] + (a[i] == 2);
        }

        while (q--)
        {
            int l, r;
            cin >> l >> r;

            BFS(cnt1[r] - cnt1[l - 1], cnt2[r] - cnt2[l - 1], r - l + 1);
            cout << d[0][0] << '\n';
        }
    }
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    freopen(name".inp", "r", stdin);
    freopen(name".out", "w", stdout);

    cin >> n >> q >> x >> y;
    FOR(i, 1, n) cin >> a[i];

    if (Sub1::CheckSub()) return Sub1::Process(), 0;
    if (Sub2::CheckSub()) return Sub2::Process(), 0;

    return 0;
}