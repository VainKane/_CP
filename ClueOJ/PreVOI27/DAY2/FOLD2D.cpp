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

int const Q = 2e4 + 5;
int LOG;

struct State { int h, x, y; };

int m, n, q;
int r1[N], c1[N], r2[N], c2[N];

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    cin >> m >> n >> q;
    FOR(i, 1, q) cin >> r1[i] >> c1[i] >> r2[i] >> c2[i];

    while (!(n & 1)) LOG++, n >>= 1;
    REP(mask, MK(LOG))
    {
        vector<State> v;
        FOR(i, 1, q)
        {
            v.push_back({0, r1[i], c1[i]});
            v.push_back({0, r2[i], c2[i]});
        }

        REP(i, LOG)
        {
            vector<State> nxt;
            for (auto &st : v)
            {
                if (!BIT(i, mask))
                {
                    nxt.push_back({h})
                }
            }
        }
    }

    return 0;
}