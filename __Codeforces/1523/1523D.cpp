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
ll Rand(ll l, ll r) { return l + (ll)rd() * rd() % (r - l + 1); }

int const N = 2e5 + 5;
int const lim = 2800;

int n, m, p;
ll a[N];

int cnt[MK(15)];

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    cin >> n >> m >> p;
    FOR(i, 1, n)
    {
        string s; cin >> s;
        REP(j, m) if (s[j] == '1') a[i] ^= MK(j);
    }

    int mx = 0;
    ll res = 0;

    auto startTime = chrono::steady_clock::now();
    while (chrono::duration_cast<chrono::milliseconds>(chrono::steady_clock::now() - startTime).count() <= lim)
    {
        int idx = Rand(1, n);
        if (__builtin_popcountll(a[idx]) <= mx) continue;

        vector<int> b;
        for (ll tmp = a[idx]; tmp; tmp ^= tmp & -tmp) b.push_back(__builtin_ctzll(tmp));

        memset(cnt, 0, sizeof cnt);
        FOR(i, 1, n)
        {
            int mask = 0;
            REP(j, sz(b)) if (BIT(b[j], a[i])) mask ^= MK(j);
            cnt[mask]++;
        }

        REP(i, p) REP(mask, MK(p)) if (BIT(i, mask)) cnt[mask ^ MK(i)] += cnt[mask];
        REP(mask, MK(p)) if (cnt[mask] >= (n + 1) / 2 && maxi(mx, __builtin_popcount(mask)))
        {
            ll haha = 0;
            for (int tmp = mask; tmp; tmp ^= tmp & -tmp) haha ^= MK(b[__builtin_ctz(tmp)]);
            res = haha;
        }
    }

    REP(i, m) cout << BIT(i, res);

    return 0;
}