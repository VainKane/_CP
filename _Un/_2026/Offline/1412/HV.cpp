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
#define name "HV"

using ll = long long;
using ii = pair<int, int>;

template <class T> bool maxi(T &x, T const &y) { return x < y ? x = y, 1 : 0; }
template <class T> bool mini(T &x, T const &y) { return x > y ? x = y, 1 : 0; }

mt19937_64 rd(time(0));
ll Rand(ll l, ll r) { return l + (ll)rd() * rd() % (r - l + 1); }

int const N = 1e6 + 5;

int n;
int a[N], b[N];

namespace Sub2
{
    bool CheckSub() { return n <= 2000; }

    ll preA[N], preB[N];
    ll val[N];

    void Process()
    {
        FOR(i, 1, n) val[i] = Rand(1, 1e18);
        FOR(i, 1, n)
        {
            preA[i] = preA[i - 1] ^ val[a[i]];
            preB[i] = preB[i - 1] ^ val[b[i]];
        }

        vector<ll> vals;
        FOR(l, 1, n) FOR(r, l, n) vals.push_back(preB[r] ^ preB[l - 1]);
        sort(all(vals));

        ll res = 0;
        FOR(l, 1, n) FOR(r, l, n)
        {
            ll x = preA[n] ^ preA[r] ^ preA[l - 1];
            res += upper_bound(all(vals), x) - lower_bound(all(vals), x);
        }

        cout << res;
    }
}

namespace Sub2Better
{
    bool CheckSub() { return n <= 2000; }

    int preMnA[N], preMxA[N];
    int sufMnA[N], sufMxA[N];

    int posB[N];

    void Process()
    {
        FOR(i, 1, n) posB[b[i]] = i;
        preMnA[0] = sufMnA[n + 1] = n + 1;

        FOR(i, 1, n)
        {
            preMnA[i] = min(preMnA[i - 1], posB[a[i]]);
            preMxA[i] = max(preMxA[i - 1], posB[a[i]]);
        }

        FORD(i, n, 1)
        {
            sufMnA[i] = min(sufMnA[i + 1], posB[a[i]]);
            sufMxA[i] = max(sufMxA[i + 1], posB[a[i]]);
        }

        int res = 0;
        FOR(l, 1, n) FOR(r, l, n) if (l != 1 || r != n)
            res += max(preMxA[l - 1], sufMxA[r + 1]) - min(preMnA[l - 1], sufMnA[r + 1]) + 1 == n - (r - l + 1);

        cout << res;
    }
}

namespace Sub3
{
    bool CheckSub() { return a[1] == b[1]; }

    int sufMnA[N], sufMxA[N];
    int sufMnB[N], sufMxB[N];

    int posA[N], posB[N];

    void Process()
    {
        FOR(i, 1, n) posA[a[i]] = i, posB[b[i]] = i;
        sufMnA[n + 1] = sufMnB[n + 1] = n + 1;

        FORD(i, n, 1)
        {
            sufMnA[i] = min(sufMnA[i + 1], posB[a[i]]);
            sufMxA[i] = max(sufMxA[i + 1], posB[a[i]]);

            sufMnB[i] = min(sufMnB[i + 1], posA[b[i]]);
            sufMxB[i] = max(sufMxB[i + 1], posA[b[i]]);
        }

        int res = 0;
        FOR(i, 1, n - 1)
        {
            res += sufMxA[i + 1] - sufMnA[i + 1] + 1 == n - i;
            res += sufMxB[i + 1] - sufMnB[i + 1] + 1 == n - i;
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

    cin >> n;
    FOR(i, 1, n) cin >> a[i];
    FOR(i, 1, n) cin >> b[i];

    // if (Sub2::CheckSub()) return Sub2::Process(), 0;
    if (Sub2Better::CheckSub()) return Sub2Better::Process(), 0;
    if (Sub3::CheckSub()) return Sub3::Process(), 0;

    return 0;
}
