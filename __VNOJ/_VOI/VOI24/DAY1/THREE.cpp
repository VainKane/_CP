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

int a[N][N];
ll sumR[N], sumC[N];

ll sumCxR[N][N], sumRxC[N][N];

multiset<ll, greater<ll>> sR, sC;
multiset<ll, greater<ll>> sRxC[N], sCxR[N];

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
    }

    m = sz(vals);
}

void Init()
{
    Compress();

    FOR(i, 1, m) memset(a[i], 0, (m + 1) * sizeof(int));
    FOR(i, 1, n) a[x[i]][y[i]] = w[i];
    
    sR.clear(), sC.clear();
    FOR(i, 1, m)
    {
        sumR[i] = sumC[i] = 0;
        FOR(j, 1, n)
        {
            if (x[j] == i) sumR[i] += w[j];
            if (y[j] == i) sumC[i] += w[j];
        }

        sR.insert(sumR[i]), sC.insert(sumC[i]);
    }

    FOR(i, 1, m)
    {
        sRxC[i].clear(), sCxR[i].clear();
        FOR(j, 1, m) sCxR[i].insert(sumCxR[i][j] = sumC[j] - a[i][j]);
        FOR(j, 1, m) sRxC[i].insert(sumRxC[i][j] = sumR[j] - a[j][i]);
    }
}

ll Get(multiset<ll, greater<ll>> &s, int k)
{
    int cnt = 0;
    ll res = 0;

    for (auto &x : s)
    {
        res += x;
        if (++cnt == k) break;
    }

    return res;
}

ll Solve()
{
    ll res = max(Get(sR, 3), Get(sC, 3));
    FOR(i, 1, m)
    {
        maxi(res, sumR[i] + Get(sCxR[i], 2));
        maxi(res, sumC[i] + Get(sRxC[i], 2));
    }

    return res;
}

void UpdateSet(multiset<ll, greater<ll>> &s, ll x, ll y) { s.erase(s.find(x)), s.insert(y); }

void Update(int idx, ll val)
{
    UpdateSet(sR, sumR[x[idx]], sumR[x[idx]] + val);
    UpdateSet(sC, sumC[y[idx]], sumC[y[idx]] + val);

    sumR[x[idx]] += val, sumC[y[idx]] += val;
    FOR(i, 1, m)
    {
        if (i != x[idx])
        {
            UpdateSet(sCxR[i], sumCxR[i][y[idx]], sumCxR[i][y[idx]] + val);
            sumCxR[i][y[idx]] += val;
        }

        if (i != y[idx])
        {
            UpdateSet(sRxC[i], sumRxC[i][x[idx]], sumRxC[i][x[idx]] + val);
            sumRxC[i][x[idx]] += val;
        }
    }
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    freopen(name".inp", "r", stdin);
    freopen(name".out", "w", stdout);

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

            Update(idx, val);
            cout << Solve() << '\n';
            Update(idx, -val);
        }
    }

    return 0;
}