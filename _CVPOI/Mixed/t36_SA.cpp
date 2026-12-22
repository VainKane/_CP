#pragma GCC optimize("O3,Ofast,unroll-loops")
#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")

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
#define name "06"

using ll = long long;
using ii = pair<int, int>;

template <class T> bool maxi(T &x, T const &y) { return x < y ? x = y, 1 : 0; }
template <class T> bool mini(T &x, T const &y) { return x > y ? x = y, 1 : 0; }

mt19937_64 rd(time(0));
ll Rand(ll l, ll r) { return l + (ll)rd() * rd() % (r - l + 1); }
double RandRad()
{
    ll x = Rand(1, 1e18), y = Rand(1, 1e18);
    return x % y / (double)y;
}

int const N = 1e5 + 5;
int const lim = 1 * 60 * 1000;
double const cool = 0.995;

int n, m;
vector<int> adj[N];

ii e[N];

ii pos[N], resPos[N];
double val, resVal;

bool mark[N];

int id[N];
int a[N][5];

void Init()
{
    FOR(i, 1, 4 * n) id[i] = i;
    shuffle(id + 1, id + 4 * n + 1, rd);

    int idx = 0;
    FOR(i, 1, n) FOR(j, 1, 4) pos[id[++idx]] = {i, j};

    // int i = 1, j = 1;
    // auto Push = [&](int idx)
    // {
    //     if (mark[idx]) return;

    //     mark[idx] = true;
    //     pos[idx] = {i, j};
    //     if (++j > 4) i++, j = 1;
    // };

    // FOR(i, 1, m) Push(e[i].F), Push(e[i].S);
    // FOR(i, 1, 4 * n) Push(i);
}

ll Dist(ii x, ii y)
{
    ll a = x.F - y.F, b = x.S - y.S;
    return a * a + b * b;
}

double Eval(ii pos[])
{
    double res = 0;
    FOR(i, 1, m) res += 1e9 / Dist(pos[e[i].F], pos[e[i].S]);
    return res;
}

void SetRes() { FOR(i, 1, 4 * n) resPos[i] = pos[i]; }

double Prob(double cur, double nxt, double t)
{
    if (nxt > cur) return 1;
    return exp((nxt - cur) / t);
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    freopen(name".txt", "r", stdin);
    freopen(name".out", "w", stdout);

    cin >> n >> n >> m;
    FOR(i, 1, m)
    {
        cin >> e[i].F >> e[i].S;
        adj[e[i].F].push_back(e[i].S);
        adj[e[i].S].push_back(e[i].F);
        mark[e[i].F] = mark[e[i].S] = true;
    }

    vector<int> nodes;
    FOR(i, 1, 4 * n) if (mark[i]) nodes.push_back(i);

    Init();
    val = resVal = Eval(pos);
    SetRes();

    double temp = 1e3;

    auto startTime = chrono::steady_clock::now();
    while (chrono::duration_cast<chrono::milliseconds>(chrono::steady_clock::now() - startTime).count() <= lim)
    {
        double progress = chrono::duration_cast<chrono::milliseconds>(chrono::steady_clock::now() - startTime).count() / (double)lim;
        cerr << fixed << setprecision(2) << progress * 100 << ": " << resVal << '\n';
    
        bool opt = true;

        for (auto &i : nodes) FOR(j, 1, 4 * n) if (j != i)
        {
            double delta = 0;
            for (auto &v : adj[i]) if (v != j) delta += 1e9 / Dist(pos[j], pos[v]) - 1e9 / Dist(pos[i], pos[v]);
            for (auto &v : adj[j]) if (v != i) delta += 1e9 / Dist(pos[i], pos[v]) - 1e9 / Dist(pos[j], pos[v]);

            if (Prob(val, val + delta, temp) >= RandRad())
            {
                swap(pos[i], pos[j]);
                val += delta;
                break;
            }
        }

        if (maxi(resVal, val)) SetRes();
        // else
        // {
        //     REP(haha, max(100, 4 * n / 10)) swap(pos[Rand(1, 4 * n)], pos[Rand(1, 4 * n)]);
        //     val = Eval(pos);
        // }

        temp *= cool;
    }

    FOR(i, 1, 4 * n) a[resPos[i].F][resPos[i].S] = i;
    FOR(i, 1, n) FOR(j, 1, 4) cout << a[i][j] << " \n"[j == 4];

    return 0;
}