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

ll m, n;
ll fib[67];

ll mask = 0;
ll xs = 0;

void Try(int pos)
{
    if (!pos)
    {
        return;
    }

    REP(haha, 2)
    {
        mask ^= MK(pos);
        xs ^= fib[pos];
    }
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    fib[1] = 1;
    FOR(i, 2, 60) fib[i] = fib[i - 1] + fib[i - 2];

    int t; cin >> t;
    while (t--)
    {
        cin >> n >> m;
    }

    return 0;
}