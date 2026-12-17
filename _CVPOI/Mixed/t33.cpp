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
#define name "t33"

using ll = long long;
using ii = pair<int, int>;

template <class T> bool maxi(T &x, T const &y) { return x < y ? x = y, 1 : 0; }
template <class T> bool mini(T &x, T const &y) { return x > y ? x = y, 1 : 0; }

mt19937_64 rd(time(0));
ll Rand(ll l, ll r) { return l + (ll)rd() * rd() % (r - l + 1); }

int const N = 509;
int const lim = 15 * 1000;

string sHaha = "xo.";
int sId[256];

int m, n;

int c[N], cnt[N];
bool a[N][N], resA[N][N];
int val, resVal;

set<int> s[N][2];
vector<ii> vo;

int GetRand(set<int> &s) { return *s.lower_bound(Rand(*s.begin(), *s.rbegin())); }

void Init()
{
    FOR(i, 1, m)
    {
        while (sz(s[i][0]) + cnt[i] < c[i])
        {
            int idx = GetRand(s[i][1]);
            s[i][1].erase(idx), s[i][0].insert(idx);
        }
    }
}

int Eval()
{
    FOR(i, 1, m) memset(a[i], 0, (n + 1) * sizeof(bool));
    for (auto &p : vo) a[p.F][p.S] = 1;

    FOR(i, 1, m) for (auto &j : s[i][1]) a[i][j] = 1;

    int res = 0;
    FOR(i, 1, m) FOR(j, 1, n)
    {
        if (i >= 3) res += a[i - 2][j] == a[i - 1][j] && a[i - 1][j] == a[i][j];
        if (j >= 3) res += a[i][j - 2] == a[i][j - 1] && a[i][j - 1] == a[i][j];
        if (i >= 3 && j >= 3) res += a[i - 2][j - 2] == a[i - 1][j - 1] && a[i - 1][j - 1] == a[i][j];
    }

    return res;
}

void SetRes() { FOR(i, 1, m) FOR(j, 1, n) resA[i][j] = a[i][j]; }

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    freopen(name".inp", "r", stdin);
    freopen(name".out", "w", stdout);

    REP(i, 3) sId[sHaha[i]] = i;

    cin >> m >> m >> n;
    FOR(i, 1, m) cin >> c[i];
    FOR(i, 1, m)
    {
        string str; cin >> str;
        FOR(j, 1, n)
        {
            if (str[j - 1] == 'o') vo.push_back({i, j});
            if (str[j - 1] == '.') s[i][1].insert(j);
            cnt[i] += str[j - 1] == 'x';
        }
    }

    Init();
    resVal = val = Eval();
    SetRes();

    auto startTime = chrono::steady_clock::now();
    while (chrono::duration_cast<chrono::milliseconds>(chrono::steady_clock::now() - startTime).count() <= lim)
    {
        cerr << resVal << '\n';
        bool opt = false;

        // FOR(i, 1, m)
        // {
        //     auto SwapOpt = [=](int j)
        //     {
        //         REP(haha, n)
        //         {
        //             int k = GetRand(s[i][1]);
        //             s[i][0].erase(j), s[i][0].insert(k);
        //             s[i][1].erase(k), s[i][1].insert(j);

        //             if (mini(val, Eval())) return true;
        //             s[i][0].erase(k), s[i][0].insert(j);
        //             s[i][1].erase(j), s[i][1].insert(k);
        //         }

        //         return false;
        //     };

        //     for (auto &j : s[i][0]) if (SwapOpt(j))
        //     {
        //         opt = true;
        //         break;
        //     }
        // }

        if (mini(resVal, val)) SetRes();
        if (!opt)
        {
            REP(haha, max(10, n / 10))
            {
                int i = Rand(1, m);
                int j = GetRand(s[i][0]), k = GetRand(s[i][1]);

                s[i][0].erase(j), s[i][0].insert(k);
                s[i][1].erase(k), s[i][1].insert(j);
            }

            val = Eval();
        }
    }

    FOR(i, 1, m)
    {
        FOR(j, 1, n) cout << sHaha[resA[i][j]];
        cout << '\n';
    }

    return 0;
}