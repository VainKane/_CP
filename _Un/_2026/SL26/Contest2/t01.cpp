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

int n;
int a[N];

vector<int> divs[N];

int lst1[N], lst2[N];

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    cin >> n;
    FOR(i, 1, n) cin >> a[i];

    FOR(i, 1, sqrt(1e5)) for (int j = i * i; j <= 1e5; j += i)
    {
        divs[j].push_back(i);
        if (i * i != j) divs[j].push_back(j / i);
    }

    ll res = 0;
    FOR(i, 1, n)
    {
        int idx = 0;
        for (auto &x : divs[a[i]])
        {
            int y = a[i] / x;
            if (y != x) maxi(idx, min(lst1[x], lst1[y]));
            else maxi(idx, lst2[x]);
        }

        res += idx;
        lst2[a[i]] = lst1[a[i]], lst1[a[i]] = i;
    }

    cout << res;

    return 0;
}