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

mt19937_64 rd(time(0));
ll Rand(ll l, ll r) { return l + rd() * 1LL * rd() % (r - l + 1); }

double RandDouble()
{
    ll x = Rand(1, 1e18), y = Rand(1, 1e18);
    return x % y / (double)y;
}

int const N = 109;
int const lim = 867;
ll const oo = 1e18 + 3;
double const cool = 0.995;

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
        int a = x[i] - x[j];
        int b = y[i] - y[j];
        c[i][j] = c[j][i] = sqrt(1LL * a * a + 1LL * b * b);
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

double Prob(double cur, double nxt, double temp)
{
    if (nxt < cur) return 1;
    return exp((cur - nxt) / temp);
}

void SetRes() { FOR(i, 1, n + 1) resId[i] = id[i]; }

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    cin >> n;
    FOR(i, 1, n) cin >> x[i] >> y[i];

    Init();
    resVal = val = Eval(id);
    SetRes();
    
    double temp = 1e2;

    auto startTime = chrono::high_resolution_clock::now();
    while (chrono::duration_cast<chrono::milliseconds>(chrono::high_resolution_clock::now() - startTime).count() <= lim)
    {
        FOR(u, 2, n) FOR(v, u + 2, n)
        {
            double d1 = c[id[u - 1]][id[u]] + c[id[v - 1]][id[v]];
            double d2 = c[id[u - 1]][id[v - 1]] + c[id[u]][id[v]];
            double delta = d2 - d1;

            if (Prob(val, val + delta, temp) >= RandDouble())
            {
                reverse(id + u, id + v);
                val += delta;
                break;
            }
        }

        if (mini(resVal, val)) SetRes();
        temp *= cool;
    }

    cout << fixed << setprecision(10) << resVal << '\n';
    FOR(i, 1, n) cout << resId[i] << ' ';

    return 0;
}