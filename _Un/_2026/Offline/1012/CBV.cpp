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
#define name "CBV"

using ll = long long;
using ii = pair<int, int>;

template <class T> bool maxi(T &x, T const &y) { return x < y ? x = y, 1 : 0; }
template <class T> bool mini(T &x, T const &y) { return x > y ? x = y, 1 : 0; }

mt19937_64 rd(time(0));
ll Rand(ll l, ll r) { return l + (ll)rd() * rd() % (r - l + 1); }

int const N = 1209;
int const lim = 4700;

int n, t, b, q;
int x[N], y[N];

int id[N], resId[N];
ll val, resVal;

void Init()
{
    FOR(i, 1, n) id[i] = i;
    shuffle(id + 1, id + n + 1, rd);
}

ll Eval(int id[])
{
    ll sx = 0, sy = 0;
    ll res = 0;
    FOR(i, 1, n)
    {
        sx += x[id[i]], sy += y[id[i]];
        maxi(res, sx * sx + sy * sy);
    }

    assert(sx == 0 && sy == 0);

    return res;
}

bool SwapOpt()
{
    int cnt = 0;
    bool opt = false;

    FOR(i, 1, n) FOR(j, i + 1, n)
    {
        if (cnt += n > 1e6) return opt;
        swap(id[i], id[j]);
        if (mini(val, Eval(id)))
        {
            opt = true;
            break;
        }

        else swap(id[i], id[j]);
    }

    return opt;
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    freopen(name".inp", "r", stdin);
    freopen(name".out", "w", stdout);

    cin >> n >> t >> b >> q;
    FOR(i, 1, n) cin >> x[i] >> y[i];

    Init();
    resVal = val = Eval(id);
    FOR(i, 1, n) resId[i] = id[i];

    auto startTime = chrono::high_resolution_clock::now();
    while (chrono::duration_cast<chrono::milliseconds>(chrono::high_resolution_clock::now() - startTime).count() <= lim)
    {
//        cerr << resVal << '\n';

        bool opt = false;

        opt |= SwapOpt();

        if (mini(resVal, val)) FOR(i, 1, n) resId[i] = id[i];
        if (!opt)
        {
            REP(haha, max(10, n / 15)) swap(id[Rand(1, n)], id[Rand(1, n)]);
            val = Eval(id);
        }
    }

    assert(Eval(resId) == resVal);
    FOR(i, 1, n) cout << resId[i] << ' ';

    return 0;
}
