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
#define name "DLC"

using ll = long long;
using ii = pair<int, int>;

template <class T> bool maxi(T &x, T const &y) { return x < y ? x = y, 1 : 0; }
template <class T> bool mini(T &x, T const &y) { return x > y ? x = y, 1 : 0; }

mt19937_64 rd(time(0));
ll Rand(ll l, ll r) { return l + (ll)rd() * rd() % (r - l + 1); }

int const N = 509;
int const lim = 4500;

int r, c, k, b, t, q, n;
int a[N][2];

int id[N], resId[N];
bool s[N], resS[N];
int val, resVal;

int bd[N][N];

void Init()
{
    FOR(i, 1, n) id[i] = i, s[i] = Rand(0, 1);
    shuffle(id + 1, id + n + 1, rd);
}

void SetRes()
{
    FOR(i, 1, n) resId[i] = id[i], resS[i] = s[i];
    resVal = val;
}

int Eval(int id[], bool s[])
{
    FOR(i, 1, r) FOR(j, 1, c / 2)
    {
        int idx = (i - 1) * (c / 2) + j;
        bd[i][2 * j - 1] = a[id[idx]][s[idx] ^ (j & 1) ^ 1];
        bd[i][2 * j] = a[id[idx]][s[idx] ^ (j & 1)];
    }

    int res = 0;
    FOR(i, 1, r) FOR(j, 1, c)
    {
        if (j & 1) res += bd[i][j] == bd[i][j - 1];
        res += bd[i][j] == bd[i + 1][j];
    }

    return res;
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    freopen(name".inp", "r", stdin);
    freopen(name".out", "w", stdout);

    cin >> r >> c >> k >> b >> t >> q;
    n = r * c / 2;
    FOR(i, 1, n) cin >> a[i][0] >> a[i][1];

    Init();
    val = Eval(id, s);
    SetRes();

    auto startTime = chrono::steady_clock::now();
    while (chrono::duration_cast<chrono::milliseconds>(chrono::steady_clock::now() - startTime).count() <= lim)
    {
        cerr << resVal << '\n';
        bool opt = false;

        FOR(i, 1, n) FOR(j, i + 1, n)
        {
            swap(id[i], id[j]);
            if (maxi(val, Eval(id, s)))
            {
                opt = true;
                break;
            }
            else swap(id[i], id[j]);
        }

        FOR(i, 1, n)
        {
            s[i] ^= 1;
            if (maxi(val, Eval(id, s))) opt = true;
            else s[i] ^= 1;
        }

        if (maxi(resVal, val)) SetRes();
        else
        {
            REP(haha, max(10, n / 10))
            {
                s[Rand(1, n)] ^= 1;
                swap(id[Rand(1, n)], id[Rand(1, n)]);
            }

            val = Eval(id, s);
        }
    }

    Eval(resId, resS);
    FOR(i, 1, r) FOR(j, 1, c) cout << bd[i][j] << " \n"[j == c];

    FOR(i, 1, n) cout << resId[i] << ' ';
    cout << '\n';
    FOR(i, 1, n) cout << resS[i] << ' ';

    return 0;
}
