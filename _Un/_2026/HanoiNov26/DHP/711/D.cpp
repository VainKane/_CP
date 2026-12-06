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
#define name ""

using ll = long long;
using ii = pair<int, int>;

template <class T> bool maxi(T &x, T const &y) { return x < y ? x = y, 1 : 0; }
template <class T> bool mini(T &x, T const &y) { return x > y ? x = y, 1 : 0; }

mt19937_64 rd(time(0));
ll Rand(ll l, ll r) { return l + rd() * 1LL * rd() % (r - l + 1); }

int const N = 109;
int const lim = 6969;
ll const oo = 1e18 + 9;

int n;
int a[N][N];

int id[N], resId[N];
ll val, resVal;

bool used[N];

void Solve()
{
    memset(used, 0, (n + 1) * sizeof(bool));
    FOR(i, 2, n)
    {
        ll sum = 0;
        vector<pair<double, int>> v;
        FOR(j, 2, n) if (!used[j])
        {
            // ll c = a[id[i - 1]][j];
            ll c = 1LL * a[id[i - 1]][j] * a[id[i - 1]][j];
            v.push_back({(double)100 / c, j});
            sum += c;
        }

        sort(all(v), greater<pair<double, int>>());

        double s = 0;
        for (auto &p : v) p.F += s, s += p.F;

        ll tmp = Rand(v[0].F, v.back().F);
        int idx = lower_bound(all(v), make_pair((double)tmp, 0)) - v.begin();

        assert(0 <= idx && idx < sz(v));
        used[id[i] = v[idx].S] = true;

        // for (auto &p : v) cout << p.F << ' ';
    }
}

ll Eval(int id[])
{
    ll res = 0;

    id[n + 1] = id[1];
    FOR(i, 1, n) res += a[id[i]][id[i + 1]];

    return res;
}

void Set() { FOR(i, 1, n) resId[i] = id[i]; }

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    cin >> n;
    FOR(i, 1, n) FOR(j, 1, n) cin >> a[i][j];

    id[1] = 1;
    resVal = oo;

    auto startTime = chrono::steady_clock::now();
    while (chrono::duration_cast<chrono::milliseconds>(chrono::steady_clock::now() - startTime).count() <= lim)
    {
        Solve();
        val = Eval(id);
        if (mini(resVal, val)) Set();
    }

    cerr << resVal << '\n';
    FOR(i, 1, n) cout << resId[i] << ' ';

    return 0;
}