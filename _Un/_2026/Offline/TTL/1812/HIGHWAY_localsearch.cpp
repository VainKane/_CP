#pragma GCC optimize("O3,Ofast,unroll-loops")
#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")

#include <bits/stdc++.h>
#include <cassert>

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
#define name "HIGHWAY"

using ll = long long;
using ii = pair<int, int>;

template <class T> bool maxi(T &x, T const &y) { return x < y ? x = y, 1 : 0; }
template <class T> bool mini(T &x, T const &y) { return x > y ? x = y, 1 : 0; }

mt19937_64 rd(time(0));
ll Rand(ll l, ll r) { return l + (ll)rd() * rd() % (r - l + 1); }

int const N = 67;
int const lim = 1.5 * 60 * 60 * 1000;
ll const oo = 1e18 + 3;
vector<int> const divs = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 18, 20, 21, 22, 24, 26, 28, 30, 33, 35, 36, 39, 40, 42, 44, 45, 48, 52, 55, 56, 60, 63, 65, 66, 70, 72, 77, 78, 80, 84, 88, 90, 91, 99, 104, 105, 110, 112, 117, 120, 126, 130, 132, 140, 143, 144, 154, 156, 165, 168, 176, 180, 182, 195, 198, 208, 210, 220, 231, 234, 240, 252, 260, 264, 273, 280, 286, 308, 312, 315, 330, 336, 360, 364, 385, 390, 396, 420, 429, 440, 455, 462, 468, 495, 504, 520, 528, 546, 560, 572, 585, 616, 624, 630, 660, 693, 715, 720, 728, 770, 780, 792, 819, 840, 858, 880, 910, 924, 936, 990, 1001, 1008, 1040, 1092, 1144, 1155, 1170, 1232, 1260, 1287, 1320, 1365, 1386, 1430, 1456, 1540, 1560, 1584, 1638, 1680, 1716, 1820, 1848, 1872, 1980, 2002, 2145, 2184, 2288, 2310, 2340, 2520, 2574, 2640, 2730, 2772, 2860, 3003, 3080, 3120, 3276, 3432, 3465, 3640, 3696, 3960, 4004, 4095, 4290, 4368, 4620, 4680, 5005, 5040, 5148, 5460, 5544, 5720, 6006, 6160, 6435, 6552, 6864, 6930, 7280, 7920, 8008, 8190, 8580, 9009, 9240, 9360, 10010, 10296, 10920, 11088, 11440, 12012, 12870, 13104, 13860, 15015, 16016, 16380, 17160, 18018, 18480, 20020, 20592, 21840, 24024, 25740, 27720, 30030, 32760, 34320, 36036, 40040, 45045, 48048, 51480, 55440, 60060, 65520, 72072, 80080, 90090, 102960, 120120, 144144, 180180, 240240, 360360, 720720};

struct State
{
    int x, y;
    ll du;
    bool operator < (State const other) const { return du > other.du; }
};

int m, n, b;

int r[N][N], c[N][N];
int resR[N][N], resC[N][N];

ll cost, resCost;
ll val, resVal;

ll d[N][N][N][N];

void Init()
{
    int x = upper_bound(all(divs), b / (n * (m - 1) + m * (n - 1))) - divs.begin() - 1;
    FOR(i, 1, m) FOR(j, 1, n - 1) r[i][j] = x;
    FOR(i, 1, m - 1) FOR(j, 1, n) c[i][j] = x;
    cost = (m * (n - 1) + n * (m - 1LL)) * divs[x];
}

void SetRes()
{
    FOR(i, 1, m) FOR(j, 1, n - 1) resR[i][j] = r[i][j];
    FOR(i, 1, m - 1) FOR(j, 1, n) resC[i][j] = c[i][j];
    resCost = cost, resVal = val;
}

void Dijkstra(int xs, int ys, ll d[][N])
{
    // FOR(i, 1, m) memset(d, 0x3f, (n + 1) * sizeof(ll));
    d[xs][ys] = 0;

    priority_queue<State> pq;
    pq.push({xs, ys, d[xs][ys]});

    while (!pq.empty())
    {
        int x = pq.top().x, y = pq.top().y;
        ll du = pq.top().du;
        pq.pop();

        if (du > d[x][y]) continue;

        if (y < n && mini(d[x][y + 1], du + divs[239 - r[x][y]])) pq.push({x, y + 1, d[x][y + 1]});
        if (y > 1 && mini(d[x][y - 1], du + divs[239 - r[x][y - 1]])) pq.push({x, y - 1, d[x][y - 1]});

        if (x < m && mini(d[x + 1][y], du + divs[239 - c[x][y]])) pq.push({x + 1, y, d[x + 1][y]});
        if (x > 1 && mini(d[x - 1][y], du + divs[239 - r[x - 1][y]])) pq.push({x - 1, y, d[x - 1][y]});
    }
}

ll Eval()
{
    FOR(i, 1, m) FOR(j, 1, n) FOR(u, 1, m) FOR(v, 1, n) d[i][j][u][v] = oo;
    FOR(i, 1, m) FOR(j, 1, n) Dijkstra(i, j, d[i][j]);

    ll res = 0;
    FOR(i, 1, m) FOR(j, 1, n) FOR(u, 1, m) FOR(v, 1, n) res += d[i][j][u][v];
    return res;
}

bool SwapOpt(int a[][N], int b[][N])
{
    int i = Rand(1, m - 1), j = Rand(1, n - 1);
    int u = Rand(1, m - 1), v = Rand(1, m - 1);

    swap(a[i][j], b[u][v]);
    if (mini(val, Eval())) return true;
    swap(a[i][j], b[u][v]);

    return false;
}

bool ToggleOpt(int a[][N])
{
    int i = Rand(1, m - 1), j = Rand(1, n - 1);
    if (a[i][j] == 239) return false;

    int id = Rand(a[i][j] + 1, a[i][j] + min(10, 239 - a[i][j]));
    int delta = -divs[a[i][j]] + divs[id];

    if (cost + delta > b) return false;

    swap(a[i][j], id);
    if (mini(val, Eval()))
    {
        cost += delta;
        return true;
    }

    swap(a[i][j], id);
    return false;
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    // freopen(name".inp", "r", stdin);
    // freopen(name".out", "w", stdout);

    cin >> m >> n >> b;

    Init();

    FOR(i, 1, m) FOR(j, 1, n - 1) cin >> r[i][j], r[i][j] = lower_bound(all(divs), r[i][j]) - divs.begin();
    FOR(i, 1, m - 1) FOR(j, 1, n) cin >> c[i][j], c[i][j] = lower_bound(all(divs), c[i][j]) - divs.begin();
    
    val = Eval();
    SetRes();

    assert(cost <= b);

    auto startTime = chrono::steady_clock::now();
    while (chrono::duration_cast<chrono::milliseconds>(chrono::steady_clock::now() - startTime).count() <= lim)
    {
        cerr << fixed << setprecision(2) << (double)chrono::duration_cast<chrono::milliseconds>(chrono::steady_clock::now() - startTime).count() / lim * 100 << ": " << resVal << '\n';

        bool opt = false;

        REP(haha, 500) opt |= SwapOpt(Rand(0, 1) ? r : c, Rand(0, 1) ? r : c);
        REP(haha, 100) opt |= ToggleOpt(Rand(0, 1) ? r : c);

        if (mini(resVal, val)) SetRes();
        if (!opt)
        {
            REP(haha, max(10, m * n / 10))
            {
                int i = Rand(1, m), j = Rand(1, n - 1);
                int id = Rand(0, Rand(0, 239));

                int delta = -divs[r[i][j]] + divs[id];
                if (cost + delta <= b) r[i][j] = id, cost += delta;
            }

            REP(haha, max(10, m * n / 10))
            {
                int i = Rand(1, m - 1), j = Rand(1, n);
                int id = Rand(0, Rand(0, 239));

                int delta = -divs[c[i][j]] + divs[id];
                if (cost + delta <= b) c[i][j] = id, cost += delta;
            }

            val = Eval();
        }

        assert(resCost <= b);
    }

    FOR(i, 1, m) FOR(j, 1, n - 1) cout << divs[resR[i][j]] << " \n"[j == n - 1];
    FOR(i, 1, m - 1) FOR(j, 1, n) cout << divs[resC[i][j]] << " \n"[j == n];

    return 0;
}