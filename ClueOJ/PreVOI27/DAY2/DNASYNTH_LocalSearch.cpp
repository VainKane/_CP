#pragma GCC optimize("O3","unroll-loops")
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
#define name "DNASYNTH"

using ll = long long;
using ii = pair<int, int>;

template <class T> bool maxi(T &x, T const &y) { return x < y ? x = y, 1 : 0; }
template <class T> bool mini(T &x, T const &y) { return x > y ? x = y, 1 : 0; }

mt19937_64 rd(time(0));
ll Rand(ll l, ll r) { return l + (ll)rd() * rd() % (r - l + 1); }

int const N = 5009;
int const BASE = 256;
int const NMOD = 2;
int const MODS[] = {(int)1e9 + 2277, (int)1e9 + 5277 };

struct Hash
{
    int x[NMOD];

    Hash() { memset(x, 0, sizeof x); }

    bool operator == (Hash const other) const
    {
        REP(k, NMOD) if (x[k] != other.x[k]) return false;
        return true;
    }
};

int const lim = 10 * 60 * 1000;

int n, k;
bool id[N], resId[N];
int val, resVal;

int pw[NMOD][N];
int hs[NMOD][N];

Hash Get(int l, int r)
{
    Hash res;
    REP(k, NMOD) res.x[k] = (ll)pw[k][n - l] * (hs[k][r] - hs[k][l - 1] + MODS[k]) % MODS[k];
    return res;
}

int Eval(bool id[])
{
    REP(k, NMOD) FOR(i, 1, n) hs[k][i] = (hs[k][i - 1] + (ll)pw[k][i - 1] * id[i]) % MODS[k];
   
    int res = 0;
    FOR(i, 1, n) FOR(l, 1, (n - i + 1) / 2) res += Get(i, i + l - 1) == Get(i + l, i + 2 * l - 1);
    return res;
}

void Init()
{
    REP(k, NMOD)
    {
        pw[k][0] = 1;
        FOR(i, 1, n) pw[k][i] = (ll)pw[k][i - 1] * BASE % MODS[k];
    }

    FOR(i, 1, n) id[i] = Rand(0, 1);
    val = Eval(id);
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    freopen(name".inp", "r", stdin);
    freopen(name".out", "w", stdout);

    cin >> n >> k;
    
    Init();
    FOR(i, 1, n) resId[i] = id;
    resVal = val;

    auto startTime = chrono::high_resolution_clock::now();

    auto GetTime = [startTime]() { return chrono::duration_cast<chrono::milliseconds>(chrono::high_resolution_clock::now() - startTime).count(); };

    int tmp = 0;
    while (true)
    {
        cerr << "Process: " << fixed << setprecision(2) << (double)GetTime() / lim * 100 << "%: " << resVal << '\n';
        if (GetTime() > lim) break;

        // if (!(++tmp & (MK(10) - 1)) && GetTime > lim) break;

        bool opt = false;

        REP(haha, 200)
        {
            int i = Rand(1, n);

            id[i] ^= 1;
            if (mini(val, Eval(id))) opt = true;
            else id[i] ^= 1;
        }

        REP(haha, 200)
        {
            int i = Rand(1, n), j = Rand(1, n);
            if (id[i] == id[j]) continue;

            id[i] ^= 1, id[j] ^= 1;
            if (mini(val, Eval(id)))
            {
                opt = true;
                break;
            }

            else id[i] ^= 1, id[j] ^= 1;
        }

        if (mini(resVal, val)) FOR(i, 1, n) resId[i] = id[i];
        if (!opt)
        {
            REP(haha, max((int)(0.17 * n), 10)) id[Rand(1, n)] ^= 1;
            val = Eval(id);
        }
    }

    assert(Eval(resId) == resVal);
    FOR(i, 1, n) cout << (resId[i] ? 'A' : 'T');

    return 0;
}