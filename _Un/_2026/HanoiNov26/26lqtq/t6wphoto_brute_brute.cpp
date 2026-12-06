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

#pragma GCC optimize("O3,Ofast,unroll-loops")
#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")
#pragma GCC target("sse,sse2,sse3,ssse3,sse4,abm,mmx,avx,tune=native")

int const N = 2 * 2e5 + 5;
// int const M = 1e6 + 5;

int n, m, k;
int a[N], b[N], c[N];

vector<int> id[N];
ll s[N], subS[N];

ll dp[2][N];
ll w[6009][6009];

vector<int> vals;
#define GetId(x) (lower_bound(all(vals), (x)) - vals.begin() + 1)

void Compress()
{
    FOR(i, 1, n)
    {
        vals.push_back(a[i]);
        vals.push_back(b[i]);
    }

    sort(all(vals));
    vals.erase(unique(all(vals)), vals.end());

    m = sz(vals);
    FOR(i, 1, n) a[i] = GetId(a[i]), b[i] = GetId(b[i]);
}

void Init()
{
    FOR(i, 1, n) id[a[i]].push_back(i), s[a[i]] += c[i];

    FOR(i, 0, m)
    {
        FOR(j, i + 1, m)
        {
            w[i][j] = w[i][j - 1] + s[j] - subS[j];
            for (auto &k : id[j]) subS[b[k]] += c[k];
        }

        memset(subS + i, 0, (m - i + 1) * sizeof(ll));
    }
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    cin >> n >> k;
    FOR(i, 1, n) cin >> a[i] >> b[i] >> c[i];

    Compress();
    Init();

    bool cur = 1;
    REP(haha, k)
    {
        cur ^= 1;
        memset(dp[cur], 0, (m + 1) * sizeof(ll));

        FOR(i, 0, m)
        {
            if (i) maxi(dp[cur][i], dp[cur][i - 1]);
            FOR(j, i + 1, m) maxi(dp[cur][j], dp[!cur][i] + w[i][j]);
        }
    }

    cout << dp[cur][m];

    return 0;
}