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
int const BK = 447;
int const GR = N / BK + 5;
int bkId[N], bkL[GR], bkR[GR];

ll bkSum[GR], val[N];
ll sum[BK + 5];

void Init()
{
    FOR(i, 1, 2e5)
    {
        int id = bkId[i] = (i - 1) / BK + 1;
        if (!bkL[id]) bkL[id] = i;
        bkR[id] = i;
    }
}

void Update(int l, int r, int delta)
{
    val[l] += delta, val[r + 1] -= delta;
    bkSum[bkId[l]] += delta, bkSum[bkId[r + 1]] -= delta;
}

ll Get(int idx)
{
    ll res = 0;
    FOR(i, 1, bkId[idx] - 1) res += bkSum[i];
    FOR(i, bkL[bkId[idx]], idx) res += val[i];
    return res;
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    Init();

    int q; cin >> q;
    while (q--)
    {
        string type;
        int x, k;

        cin >> type >> x;
        if (type == "ADD" || type == "DEL")
        {
            x = type == "ADD" ? x : -x;

            cin >> k;
            if (k <= BK) sum[k] += x;
            else for (int i = 1; i <= 2e5; i += 2 * k) Update(i, min((int)2e5, i + k - 1), x);
        }
        else
        {
            ll res = Get(x);
            FOR(i, 1, BK)
            {
                int r = x % (2 * i);
                if (1 <= r && r <= i) res += sum[i];
            }

            cout << res << '\n';
        }
    }

    return 0;
}