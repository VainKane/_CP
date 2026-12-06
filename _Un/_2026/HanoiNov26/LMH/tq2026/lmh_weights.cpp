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

int GCD(int a, int b)
{
    while (true)
    {
        if (a == 0 || b == 0 || a == b) return a | b;
        if (a > b) a %= b; else b %= a;
    }
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    int n, x; cin >> n;
    
    vector<ii> v;
    ll res = 0;

    FOR(i, 1, n)
    {
        cin >> x;

        vector<ii> nxt;
        for (auto &p : v)
        {
            int d = GCD(x, p.F);
            if (nxt.empty() || d != nxt.back().F) nxt.push_back({d, p.S});
        }

        if (nxt.empty() || x != nxt.back().F) nxt.push_back({x, i});
        v = nxt;

        if (v[0].F == 1)
        {
            if (sz(v) > 1) res += v[1].S - 1;
            else res += i;
        }
    }

    cout << res;

    return 0;
}