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

struct FenwickTree
{
    vector<ll> bit;
    int n;

    FenwickTree(int _n = 0)
    {
        n = _n;
        bit.assign(n + 5, 0);
    }

    void Update(int idx, int val) { for (; idx <= n; idx += idx & -idx) bit[idx] += val; }

    int Get(ll val)
    {
        int pos = 0; ll sum = 0;
        FORD(i, 31 - __builtin_clz(n), 0) if ((pos | MK(i)) <= n && sum + bit[pos | MK(i)] <= val)
            sum += bit[pos |= MK(i)];

        return pos;
    }
};

int n, q;

ii a[N];
int id[N];

FenwickTree bit;

bool mark[N];
int res[N];

void SolveFirst()
{
    int x, y, k;
    cin >> x >> y >> k;

    REP(i, k)
    {
        int x; cin >> x;
        mark[id[x]] = true;
    }

    vector<int> v;
    FOR(i, 1, n) if (!mark[i]) v.push_back(i);

    int cnt = 0;
    FOR(i, 1, n)
    {
        if (x >= a[i].F) res[a[i].S] = 1, x -= a[i].F;
        else if (y >= a[i].F) res[a[i].S] = 2, y -= a[i].F;
        cnt += res[a[i].S] != 0;
    }

    cout << cnt << '\n';
    FOR(i, 1, n) cout << res[i];
    cout << '\n';
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    cin >> n >> q;
    FOR(i, 1, n) cin >> a[i].F, a[i].S = i;

    sort(a + 1, a + n + 1);

    bit = FenwickTree(n);
    FOR(i, 1, n) bit.Update(i, a[i].F), id[a[i].S] = i;

    SolveFirst(); q--;
    while (q--)
    {
        int x, y, k;
        cin >> x >> y >> k;

        vector<int> v(k);
        REP(i, k) cin >> v[i], v[i] = id[v[i]];
        sort(all(v));

        for (auto &i : v) bit.Update(i, -a[i].F);

        int pos = bit.Get(x + y);
        pos -= upper_bound(all(v), pos) - v.begin();
        cout << pos - 1 << ' ';

        for (auto &i : v) bit.Update(i, a[i].F);
    }

    return 0;
}