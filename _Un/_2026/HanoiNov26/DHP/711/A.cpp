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

int const N = 2e5 + 5;

int n, y;

ll l[N], r[N];
int d[3 * N], pre[3 * N];

vector<ll> vals;
int GetId(ll x) { return lower_bound(all(vals), x) - vals.begin() + 1; }

void Compress()
{
    FOR(i, 1, n)
    {
        vals.push_back(l[i]);
        vals.push_back(r[i]);
        vals.push_back(r[i] + 1);
    }

    sort(all(vals));
    vals.erase(unique(all(vals)), vals.end());
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    cin >> n >> y;

    FOR(i, 1, n)
    {
        int h, u, v;
        cin >> h >> u >> v;
        l[i] = h + 1LL * y * u;
        r[i] = h + 1LL * y * v;
    }

    Compress();

    FOR(i, 1, n) d[GetId(l[i])]++, d[GetId(r[i] + 1)]--;
    FOR(i, 1, sz(vals)) pre[i] = pre[i - 1] + d[i];

    int mx = *max_element(pre + 1, pre + sz(vals) + 1);
    ll cnt = 0;

    int j = 1;
    for (int i = 1; i <= sz(vals); i = j)
    {
        for (j = i; j <= sz(vals) && pre[j] == pre[i]; j++);
        if (pre[i] == mx) cnt += vals[j - 2] - vals[i - 1] + 1;
    }

    cout << mx << ' ' << cnt;

    return 0;
}