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

int const N = 5e5 + 5;

int h, k;
vector<ll> a;

ll Get(int p, int q)
{
    ll x = 1;
    while (p != 1 || q != 1)
    {
        if (p < q) x <<= 1, q -= p;
        else x = x << 1 | 1, p -= q;
    }

    return x;
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    cin >> h >> k;
    FOR(i, 1, k)
    {
        int p, q;
        cin >> p >> q;
        a.push_back(Get(p, q));
    }

    sort(all(a), greater<ll>());
    a.erase(unique(all(a)), a.end());

    int res = 0, pt = 0;
    deque<ll> q;

    while (pt < sz(a) || sz(q) > 1)
    {
        ll x = max(pt == sz(a) ? 0 : a[pt], q.empty() ? 0 : q.front());
        if (!q.empty() && x == q.front()) q.pop_front();
        else pt++;

        x >>= 1;

        while (!q.empty() && x == q.back()) q.pop_back();
        while (pt < sz(a) && a[pt] == x) pt++;
        q.push_back(x);
        res++;
    }

    cout << res;

    return 0;
}