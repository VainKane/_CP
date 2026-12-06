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

int n, k;

int a[N];
string s;

vector<int> pos[2];

ll C2(int x) { return 1LL * x * (x - 1) / 2; }

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    cin >> n >> k;
    FOR(i, 1, n) cin >> a[i];

    cin >> s;
    s = " " + s;

    FOR(i, 1, n) if (s[i] == 'L') pos[a[i] & 1].push_back(a[i]);
    REP(i, 2) sort(all(pos[i]));

    ll res = 0;
    FOR(i, 1, n) if (s[i] == 'R')
        res += upper_bound(all(pos[a[i] & 1]), 2LL * k + a[i]) - upper_bound(all(pos[a[i] & 1]), a[i]);

    sort(a + 1, a + n + 1);

    int j = 1;
    for (int i = 1; i <= n; i = j)
    {
        for (j = i; j <= n && a[i] == a[j]; j++);
        res += C2(j - i);
    }

    cout << res;

    return 0;
}