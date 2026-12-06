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
#define name "CAMP"

using ll = long long;
using ii = pair<int, int>;

template <class T> bool maxi(T &x, T const &y) { return x < y ? x = y, 1 : 0; }
template <class T> bool mini(T &x, T const &y) { return x > y ? x = y, 1 : 0; }

int const N = 36;
int const R = 100;
int const PI = 3.14159265359;
ll const oo = 1e18 + 3;

struct DSU
{
    vector<int> par, sz;
    int n;

    void MakeSet() { FOR(i, 1, n) par[i] = i, sz[i] = 1; }

    DSU(int _n = 0)
    {
        n = _n;
        par = sz = vector<int>(n + 5, 0);
        MakeSet();
    }

    int Find(int v) { return par[v] == v ? v : par[v] = Find(par[v]); }

    bool Union(int u, int v)
    {
        u = Find(u), v = Find(v);
        if (u == v) return false;

        if (sz[u] < sz[v]) swap(u, v);
        sz[u] += sz[v];
        par[v] = u;

        return true;
    }
};

struct Edge
{
    int u, v; double w;
    bool operator < (Edge const other) const { return w < other.w; }
};

int n;
int a[N];
double A;

pair<double, double> pt[N];

vector<Edge> e, iniE;
vector<ii> adj, resAdj;

DSU dsu;

double Dist(pair<double, double> x, pair<double, double> y)
{
    double a = y.F - x.F, b = y.S - x.S;
    return sqrt(a * a + b * b);
}

pair<double, double> Get(double x) { return {R * cos(x * PI / 180), R * sin(x * PI / 180)}; }

double MST()
{
    dsu.MakeSet();
    adj.clear();

    sort(all(e));
    int cnt = 0;

    double res = 0;

    for (auto &ed : e) if (dsu.Union(ed.u, ed.v))
    {
        res += ed.w;
        adj.push_back({ed.u, ed.v});
        if (++cnt == n) break;
    }

    return res;
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    freopen(name".inp", "r", stdin);
    freopen(name".out", "w", stdout);

    cin >> n;
    FOR(i, 1, n) cin >> a[i];
    cin >> A;

    FOR(i, 1, n) pt[i] = Get(a[i]);
    dsu = DSU(n + 1);

    double res = oo;
    double xs, ys;

    FOR(i, 1, n) FOR(j, i + 1, n) iniE.push_back({i, j, Dist(pt[i], pt[j])});

    double st = 0.01;
    for (double x = -100; x <= 100; x += st) for (double y = -100; y <= 100; y += st) if (Dist({x, y}, {0, 0}) <= R)
    {
        e = iniE;
        FOR(i, 1, n) e.push_back({i, n + 1, Dist(pt[i], {x, y})});
        if (mini(res, MST())) resAdj = adj, xs = x, ys = y;
    }

    cout << res << '\n';
    cout << fixed << setprecision(4) << xs << ' ' << ys << '\n';
    for (auto &e : resAdj) cout << fixed << setprecision(4) << e.F << ' ' << e.S << '\n';

    return 0;
}