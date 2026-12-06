#include <bits/stdc++.h>
#include <cassert>

#ifndef LOCALONLY
#include "pairslib.h"
#endif // LOCALONLY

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
#define name "d8pairsz"

using ll = long long;
using ii = pair<int, int>;

template <class T> bool maxi(T &x, T const &y) { return x < y ? x = y, 1 : 0; }
template <class T> bool mini(T &x, T const &y) { return x > y ? x = y, 1 : 0; }

#ifdef LOCALONLY
void take(int u, int v)
{
    cout << u << ' ' << v << '\n';
}
#endif // LOCALONLY

int const N = 2e5 + 5;

int n, k = 1e4;
int a[N];

pair<ll, int> dp[N];
bool trace[N];

pair<ll, int> Get(ll c)
{
    FOR(i, 2, n)
    {
        trace[i] = false;
        dp[i] = dp[i - 1];
        if (mini(dp[i], {dp[i - 2].F + a[i] - a[i - 1] + c, dp[i - 2].S - 1})) trace[i] = true;
    }

    return dp[n];
}

string Bin(int x)
{
    string res = "";
    REP(i, 32 - __builtin_clz(x)) res += BIT(i, x) + '0';

    // assert(res != "");
    return res;
}

int Int(string x)
{
    int res = 0;
    REP(i, sz(x)) if (x[i] == '1') res ^= MK(i);
    return res;
}

namespace personA
{
    vector<string> Alice(vector<int> const &_vx)
    {
        n = sz(_vx);
        FOR(i, 1, n) a[i] = _vx[i - 1];

        sort(a + 1, a + n + 1);

        assert(n == 2e5 && k == 1e4);

        ll l = -2e14, r = 2e14;
        ll pen = 0;

        while (l <= r)
        {
            ll mid = l + r >> 1;
            auto val = Get(mid);

            if (-val.S >= k) pen = mid, l = mid + 1;
            else r = mid - 1;
        }

        assert(-Get(pen).S >= k);
        Get(pen);
        vector<int> pt;

        ll dist = Get(pen).F - k * pen;
        ll tmpDist = 0;

        int i = n, cnt = 0, j;
        while (i > 1)
        {
            if (trace[i] && ++cnt <= k)
            {
                if (pt.empty()) pt.push_back(a[i]);
                else pt.push_back(a[j] - a[i]);
                pt.push_back(a[i] - a[i - 1]);

                j = i - 1;

                tmpDist += a[i] - a[i - 1];
            }

            i -= 1 + trace[i];
        }

        // assert(dist == tmpDist);
        // cerr << dist << ' ' << tmpDist;
        // for (auto &p : pt) cout << p << ' ';

        vector<string> res;
        for (auto &x : pt) res.push_back(Bin(x));

        assert(sz(res) == 2 * k);
        return res;
    }
}

namespace personB
{
    void Bob(vector<string> const &_vs)
    {
        int x, y = 0;
        for (int i = 1; i < sz(_vs); i += 2)
        {
            if (i == 1) x = Int(_vs[0]);
            else x = y - Int(_vs[i - 1]);
            y = x - Int(_vs[i]);
            take(x, y);
        }
    }
}

#ifdef LOCALONLY
int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    freopen(name".inp", "r", stdin);
    freopen(name".ans", "w", stdout);

    int n; cin >> n;
    vector<int> v(n);
    REP(i, n) cin >> v[i];

    // n = 5, k = 2;
    // vector<int> v = {1, 3, 4, 6, 12};

    vector<string> a = personA::Alice(v);
    personB::Bob(a);

    return 0;
}
#endif // LOCALONLY