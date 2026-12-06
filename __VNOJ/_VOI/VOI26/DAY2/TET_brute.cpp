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
#define name "TET"

using ll = long long;
using ii = pair<int, int>;

template <class T> bool maxi(T &x, T const &y) { return x < y ? x = y, 1 : 0; }
template <class T> bool mini(T &x, T const &y) { return x > y ? x = y, 1 : 0; }

int const N = 2e5 + 5;

int n, q;
int a[N];
bool mark[N];

int Solve(int l, int r)
{
    if (l > r) return 0;
    vector<vector<int>> v;

    v.push_back({});
    FOR(i, l, r) v.back().push_back(a[i]);

    FOR(i, l, r) FOR(j, i + 1, r)
    {
        reverse(a + i, a + j + 1);
        v.push_back({});
        FOR(k, l, r) v.back().push_back(a[k]);
        reverse(a + i, a + j + 1);
    }

    sort(all(v));
    v.erase(unique(all(v)), v.end());

    return sz(v);
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    freopen(name".inp", "r", stdin);
    freopen(name".ans", "w", stdout);

    cin >> n >> q;
    FOR(i, 1, n) cin >> a[i];

    mark[0] = mark[n + 1] = true;
    while (q--)
    {
        int p; cin >> p;
        mark[p] = true;

        int idx = 0, res = 0;
        FOR(i, 1, n + 1) if (mark[i])
        {
            maxi(res, Solve(idx + 1, i - 1));
            idx = i;
        }

        cout << res << '\n';
    }

    return 0;
}