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

int const N = 1e5 + 5;
int const oo = 1e9 + 9;

int n, m;
ii a[N];
ll suf[N];

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    int t; cin >> t;
    while (t--)
    {
        cin >> n >> m;
        FOR(i, 1, m) cin >> a[i].F >> a[i].S;
    
        sort(a + 1, a + m + 1);
        suf[m + 1] = 0;
        FORD(i, m, 1) suf[i] = suf[i + 1] + a[i].F;
    
        ll res = 0;
        FOR(i, 1, m)
        {
            int j = upper_bound(a + 1, a + m + 1, ii(a[i].S, oo)) - a;
            int k = m - j + 1;
    
            if (k >= n) maxi(res, suf[m - n + 1]);
            else maxi(res, suf[j] + (j > i) * a[i].F + (n - k - (ll)(j > i)) * a[i].S);
        }
    
        cout << res << '\n';
    }

    return 0;
}