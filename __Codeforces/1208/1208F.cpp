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

int const N = 1e6 + 5;
int const LOG = 21;

int n;
int a[N];

pair<int, int> id[MK(LOG)];

void Push(int mask, int idx)
{
    if (idx > id[mask].F) id[mask].S = id[mask].F, id[mask].F = idx;
    else maxi(id[mask].S, idx);
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    cin >> n;
    FOR(i, 1, n) cin >> a[i], Push(a[i], i);

    REP(i, LOG) REP(mask, MK(LOG)) if (BIT(i, mask))
        Push(mask ^ MK(i), id[mask].F), Push(mask ^ MK(i), id[mask].S);

    int res = 0;
    FOR(i, 1, n)
    {
        int val = 0;
        FORD(j, LOG - 1, 0) if (id[(val ^ MK(j) ^ (val ^ MK(j)) & a[i])].S > i) val ^= MK(j);
        maxi(res, val);
    }

    cout << res;

    return 0;
}