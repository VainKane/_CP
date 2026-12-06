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
#define name "THREE"

using ll = long long;
using ii = pair<int, int>;

template <class T> bool maxi(T &x, T const &y) { return x < y ? x = y, 1 : 0; }
template <class T> bool mini(T &x, T const &y) { return x > y ? x = y, 1 : 0; }

int const N = 2009;

int n, m, q;
int x[N], y[N], w[N];

ll a[N][N];
ll sumR[N], sumC[N];

void Compress()
{
    vector<int> vals;
    FOR(i, 1, n) vals.push_back(x[i]), vals.push_back(y[i]);

    sort(all(vals));
    vals.erase(unique(all(vals)), vals.end());

    FOR(i, 1, n)
    {
        x[i] = lower_bound(all(vals), x[i]) - vals.begin() + 1;
        y[i] = lower_bound(all(vals), y[i]) - vals.begin() + 1;

        a[x[i]][y[i]] = w[i];
    }

    m = sz(vals);
}

void Init()
{
    FOR(i, 1, m) memset(a[i], 0, (m + 1) * sizeof(int));
    Compress();
    
    FOR(i, 1, m)
    {
        sumR[i] = sumC[i] = 0;
        FOR(j, 1, n)
        {
            if (x[j] == i) sumR[i] += w[j];
            if (y[j] == i) sumC[i] += w[j];
        }
    }
}

ll Solve()
{
    ll res = 0;
    FOR(i, 1, m) FOR(j, 1, m) FOR(k, 1, m)
    {
        if (i != j && k != i && k != j)
        {
            maxi(res, sumR[i] + sumR[j] + sumR[k]);
            maxi(res, sumC[i] + sumC[j] + sumC[k]);
        }

        if (j != k)
        {
            maxi(res, sumR[i] + sumC[j] + sumC[k] - a[i][j] - a[i][k]);
            maxi(res, sumR[j] + sumR[k] + sumC[i] - a[j][i] - a[k][i]);
        }
    }

    return res;
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);
    
    freopen(name".inp", "r", stdin);
    freopen(name".ans", "w", stdout);

    int t; cin >> t;
    while (t--)
    {
        cin >> n >> n >> q;
        FOR(i, 1, n) cin >> x[i] >> y[i] >> w[i];

        Init();
        cout << Solve() << '\n';

        while (q--)
        {
            int idx;
            ll val;

            cin >> idx >> val;
            a[x[idx]][y[idx]] += val;
            sumR[x[idx]] += val, sumC[y[idx]] += val;

            cout << Solve() << '\n';

            a[x[idx]][y[idx]] -= val;
            sumR[x[idx]] -= val, sumC[y[idx]] -= val;
        }
    }

    return 0;
}