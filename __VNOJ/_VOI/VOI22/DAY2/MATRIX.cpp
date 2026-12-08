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
#define name "MATRIX"

using ll = long long;
using ii = pair<int, int>;

template <class T> bool maxi(T &x, T const &y) { return x < y ? x = y, 1 : 0; }
template <class T> bool mini(T &x, T const &y) { return x > y ? x = y, 1 : 0; }

int const MOD = 1e9 + 7;

void Add(int &x, int const &y)
{
    x += y;
    if (x >= MOD) x -= MOD;
}

int GCD(int a, int b)
{
    while (true)
    {
        if (a == 0 || b == 0 || a == b) return a | b;
        if (a > b) a %= b; else b %= a;
    }
}

int m, n;

namespace Sub1
{
    bool CheckSub() { return true; }

    int const N = 1e4 + 5;

    vector<int> cp[N];
    vector<vector<int>> a;

    bitset<N * N> mark; 

    void Process()
    {
        a.assign(m + 5, vector<int>(n + 5, 0));

        FOR(i, 1, max(m, n)) FOR(j, 1, i - 1) if (GCD(i, j) == 1) cp[i].push_back(j);
        vector<int> id;

        int res = 0;
        FOR(i, 1, m) FOR(j, 1, n)
        {
            for (auto &k : cp[j]) mark[a[i][k]] = 1;
            for (auto &k : cp[i]) mark[a[k][j]] = 1;

            FOR(k, 1, m * n) if (!mark[k])
            {
                Add(res, a[i][j] = k);
                break;
            }

            for (auto &k : cp[j]) mark[a[i][k]] = 0;
            for (auto &k : cp[i]) mark[a[k][j]] = 0;
        }

        cout << res;
    }
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    freopen(name".inp", "r", stdin);
    freopen(name".out", "w", stdout);

    cin >> m >> n;
    if (Sub1::CheckSub()) return Sub1::Process(), 0;

    return 0;
}