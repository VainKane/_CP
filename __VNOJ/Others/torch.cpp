#pragma GCC optimize("O3,Ofast,unroll-loops")
#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")

#include <iostream>
#include <cmath>
#include <random>
#include <algorithm>
#include <iomanip>
#include <chrono>

using namespace std;

#define FOR(i, a, b) for (int i = (a), _b = (b); i <= _b; i++)
#define REP(i, n) for (int i = 0, _n = (n); i < _n; i++)

using ll = long long;

template <class T> bool mini(T &x, T const &y) { return x > y ? x = y, 1 : 0; }

mt19937_64 rd(time(0));
ll Rand(ll l, ll r) { return l + rd() * 1LL * rd() % (r - l + 1); }

int const N = 109;
int const lim = 880;
ll const oo = 1e18 + 3;

int n;
int x[N], y[N];

bool used[N];
double c[N][N];

int id[N], resId[N];
double val, resVal;

void Init()
{
    FOR(i, 1, n) FOR(j, 1, n)
    {
        ll a = x[i] - x[j];
        ll b = y[i] - y[j];
        c[i][j] = c[j][i] = sqrt(a * a + b * b);
    }

    used[1] = true;
    id[1] = id[n + 1] = 1;

    FOR(i, 2, n)
    {
        int v = 0;
        double dist = oo;

        FOR(j, 1, n) if (!used[j] && mini(dist, c[id[i - 1]][j])) v = j;
        used[v] = true;
        id[i] = v;
    }
}

double Eval(int id[])
{
    double res = 0;
    FOR(i, 1, n) res += c[id[i]][id[i + 1]];
    return res;
}

void SetRes() { FOR(i, 1, n + 1) resId[i] = id[i]; resVal = val; }

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    cin >> n;
    FOR(i, 1, n) cin >> x[i] >> y[i];

    Init();
    resVal = val = Eval(id);
    SetRes();

    double delta;
    bool opt;
    
    auto startTime = chrono::steady_clock::now();
    while (chrono::duration_cast<chrono::milliseconds>(chrono::steady_clock::now() - startTime).count() <= lim)
    {
        opt = false;
        FOR(u, 2, n) FOR(v, u + 2, n + 1)
        {
            delta = c[id[u - 1]][id[v - 1]] + c[id[u]][id[v]] - c[id[u - 1]][id[u]] - c[id[v - 1]][id[v]];
            if (delta < 0)
            {
                reverse(id + u, id + v);
                val += delta;
                opt = true;
                // break;
            }
        }

        if (mini(resVal, val)) SetRes();
        if (!opt) REP(haha, max(10, n / 10))
        {
            swap(id[Rand(2, n)], id[Rand(2, n)]);
            val = Eval(id);
        }
    }

    cout << fixed << setprecision(5) << resVal << '\n';
    FOR(i, 1, n) cout << resId[i] << ' ';

    return 0;
}