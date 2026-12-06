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
#define name "POST"

using ll = long long;
using ii = pair<int, int>;

template <class T> bool maxi(T &x, T const &y) { return x < y ? x = y, 1 : 0; }
template <class T> bool mini(T &x, T const &y) { return x > y ? x = y, 1 : 0; }

int const N = 3e5 + 5;

int n, q;
int a[N];

namespace Sub3
{
    bool CheckSub() { return n <= 5000; }

    int const N = 5009;

    int last[N];
    int pre[N], nxt[N];

    int pref[N][N];
    ll f[N][N];

    void Compress()
    {
        vector<int> vals;
        
        FOR(i, 1, n) vals.push_back(a[i]);
        sort(all(vals));
        vals.erase(unique(all(vals)), vals.end());

        FOR(i, 1, n) a[i] = lower_bound(all(vals), a[i]) - vals.begin() + 1;
    }

    void Process()
    {
        Compress();

        FORD(i, n, 1)
        {
            nxt[i] = last[a[i]];
            last[a[i]] = i;
        }

        memset(last, 0x3f, sizeof last);
        FOR(i, 1, n)
        {
            pre[i] = last[a[i]];
            last[a[i]] = i;
        }

        FORD(l, n, 1)
        {
            int mn = n + 1, mx = 0;
            FOR(r, l, n)
            {
                mini(mn, pre[r]), maxi(mx, nxt[r]);
                pref[l][r] = pref[l][r - 1] + (l <= mn && mx <= r);
            }
        }

        FORD(l, n, 1) FOR(r, l, n) f[l][r] = f[l + 1][r] + pref[l][r];

        while (q--)
        {
            int l, r;
            cin >> l >> r;
            cout << f[l][r] << '\n';
        }
    }
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    freopen(name".inp", "r", stdin);
    freopen(name".out", "w", stdout);

    cin >> n >> q;
    FOR(i, 1, n) cin >> a[i];

    if (Sub3::CheckSub()) return Sub3::Process(), 0;

    return 0;
}