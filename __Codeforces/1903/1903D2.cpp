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

int n, q;

int cnt[MK(20)];
ll sum[MK(20)][20];

ll s = 0;

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    cin >> n >> q;
    FOR(i, 1, n)
    {
        int x; cin >> x;
        cnt[x]++;
        REP(i, 20) sum[x][i] += x & (MK(i) - 1);

        s += MK(20) - x;
    }

    REP(i, 20) REP(mask, MK(20)) if (BIT(i, mask))
    {
        cnt[mask ^ MK(i)] += cnt[mask];
        REP(j, 20) sum[mask ^ MK(i)][j] += sum[mask][j];
    }

    while (q--)
    {
        ll k; cin >> k;

        if (k >= s)
        {
            cout << MK(20) + (k - s) / n << '\n';
            continue;
        }

        int res = 0;
        FORD(i, 19, 0)
        {
            ll req = (ll)(n - cnt[res ^ MK(i)]) * MK(i);
            req -= sum[res][i] - sum[res ^ MK(i)][i];
            if (k >= req) res ^= MK(i), k -= req;
        }

        cout << res << '\n';
    }

    return 0;
}