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

int const N = 109;
int const oo = 1e9 + 9;
int const lim = 6969;

int n;
int a[N][N];

int id[N], resId[N];
ll val, resVal;

bool used[N];

void Init()
{
    id[1] = 1;
    FOR(i, 2, n)
    {
        ii mn = {oo, 0};
        FOR(j, 2, n) if (!used[j]) mini(mn, {a[id[i - 1]][j], j});
        used[id[i] = mn.S] = true;
    }
}

ll Eval(int id[])
{
    ll res = 0;

    id[n + 1] = id[1];
    FOR(i, 1, n) res += a[id[i]][id[i + 1]];

    return res;
}

void Set() { FOR(i, 1, n) resId[i] = id[i]; resVal = val; }
ll Get(int l, int r, int u, int v) { return a[id[l - 1]][u] + a[v][id[r + 1]]; }

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    cin >> n;
    FOR(i, 1, n) FOR(j, 1, n) cin >> a[i][j];

    Init();
    resVal = val = Eval(id);
    Set();

    auto startTime = chrono::high_resolution_clock::now();
    while (chrono::duration_cast<chrono::milliseconds>(chrono::high_resolution_clock::now() - startTime).count() <= lim)
    {
        bool opt = false;
        id[n + 1] = id[1];

        REP(haha, 5)
        {
            ll mn = 0;
            int len, u, v;

            FORD(k, min(n / 2, 20), 1) FOR(i, 2, n - 2 * k) FOR(j, i + k + 1, n - k + 1)
            {
                ll delta = Get(i, i + k - 1, id[j], id[j + k - 1]) + Get(j, j + k - 1, id[i], id[i + k - 1])
                        - Get(i, i + k - 1, id[i], id[i + k - 1]) - Get(j, j + k - 1, id[j], id[j + k - 1]);
            
                if (mini(mn, delta)) len = k, u = i, v = j;
                // if (delta < 0)
                // {
                //     REP(p, k) swap(id[i + p], id[j + p]);
                //     val += delta;
                //     opt = true;
                // }
            }

            if (mn < 0)
            {
                REP(p, len) swap(id[u + p], id[v + p]);
                val += mn;
                opt = true;
            }
        }
        
        if (val < resVal) Set();
        if (!opt)
        {
            REP(haha, n / 12) swap(id[Rand(1, n)], id[Rand(1, n)]);
            val = Eval(id);
        }
    }

    cerr << resVal << '\n';
    FOR(i, 1, n) cout << resId[i] << ' ';

    return 0;
}