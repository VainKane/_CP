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
int const MOD = 1e9 + 7;
int const BK = 447;
int const GR = N / BK + 5;
int bkId[N], bkL[GR], bkR[GR];

struct Query
{
    int l, r, k, id;

    bool operator < (Query const other) const
    {
        if (bkId[l] != bkId[other.l]) return bkId[l] < bkId[other.l];
        return r < other.r;
    }
};

int n, q;

ii a[N];
int val[N], inv[N];

Query qr[N];

int cnt[GR], prod[GR];
bool mark[N];

int res[N];

void Update(int idx, int delta)
{
    int id = bkId[idx];
    prod[id] = 1LL * prod[id] * (delta == 1 ? val[idx] : inv[val[idx]]) % MOD;

    cnt[id] += delta;
    mark[idx] ^= 1;
}

int Get(int l, int r, int &k)
{
    int res = 1;

    if (bkId[l] == bkId[r])
    {
        FORD(i, r, l) if (mark[i])
        {
          q  res = 1LL * res * val[i] % MOD;
            if (!--k) break;
        }

        return res;
    }

    res = Get(bkL[bkId[r]], r, k);
    FORD(i, bkId[r] - 1, bkId[l] + 1)
    {
        if (k <= cnt[i]) return 1LL * res * Get(bkL[i], bkR[i], k);
        if (k > cnt[i])
        { 
            res = 1LL * res * prod[i] % MOD;
            k -= cnt[i];
        }
    }

    return 1LL * res * Get(l, bkR[bkId[l]], k) % MOD;
}

void Init()
{
    inv[0] = 1;
    FOR(i, 1, 2e5)
    {
        int id = bkId[i] = (i - 1) / BK + 1;
        if (!bkL[id]) bkL[id] = i;
        bkR[id] = i;

        inv[i] = MOD - 1LL * (MOD / i) * inv[MOD % i] % MOD;
    }
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    cin >> n >> q;
    FOR(i, 1, n) cin >> a[i].F, a[i].S = i;
    FOR(i, 1, q)
    {
        int l, r, k;
        cin >> l >> r >> k;

        l++, r++;
        qr[i] = {l, r, k, i};
    }

    Init();
    sort(qr + 1, qr + q + 1);

    int l = 1, r = 0;
    FOR(i, 1, q)
    {
        while (r < qr[i].r) Update(++r, 1);
        while (r > qr[i].r) Update(r--, -1);

        while (l > qr[i].l) Update(--l, 1);
        while (l < qr[i].l) Update(l++, -1);

        res[qr[i].id] = Get(qr[i].l, qr[i].r, qr[i].k);
    }

    FOR(i, 1, q) cout << res[i] << '\n';

    return 0;
}