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

int n, d, s;
set<ii> ms;

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    cin >> n >> d >> s;
    FOR(i, 1, n)
    {
        int x; cin >> x;
        ms.insert({x, i});
    }

    vector<ii> res;
    while (!ms.empty())
    {
        int mn = ms.begin()->F, mx = ms.rbegin()->F;
        if (mn + mx == s)
        {
            res.push_back({ms.begin()->S, ms.rbegin()->S});
            ms.erase(ms.begin()); ms.erase(*ms.rbegin());
        }
        else if (mn + mx < s)
        {
            int idx = ms.begin()->S;
            ms.erase(ms.begin());

            auto it = ms.lower_bound({mn + d, 0});
            if (it == ms.end() || it->F != mn + d) return !(cout << -1);

            res.push_back({idx, it->S});
            ms.erase(it);
        }
        else
        {
            int idx = ms.rbegin()->S;
            ms.erase(*ms.rbegin());

            auto it = ms.lower_bound({mx - d, 0});
            if (it == ms.end() || it->F != mx - d) return !(cout << -1);

            res.push_back({idx, it->S});
            ms.erase(it);
        }
    }

    for (auto &p : res) cout << p.F << ' ' << p.S << '\n';

    return 0;
}
