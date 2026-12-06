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

#pragma GCC optimize("O3,Ofast,unroll-loops")
#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")
#pragma GCC target("sse,sse2,sse3,ssse3,sse4,abm,mmx,avx,tune=native")

int const N = 2e5 + 5;
int const M = 1e7 + 5;
int const P = 670000;

int const BK = 500;
int const GR = P / BK + 5;
int bkId[P], bkL[GR], bkR[GR];

struct Query
{
    int l, r, id;

    void Input(int _id = 0) { cin >> l >> r; id = _id; }

    bool operator < (Query const other) const
    {
        if (bkId[l] != bkId[other.l]) return bkId[l] < bkId[other.l];
        return r < other.r;
    }
};

int n, q;
int a[N];

int spf[M];
vector<int> primes;

int cnt[P];
int bkCnt[GR], avail[GR];

Query qr[N];
vector<int> f[N];

int res[N];

int GetId(int x) { return lower_bound(all(primes), x) - primes.begin() + 1; }

void Sieve()
{
    FOR(i, 1, 1e7) spf[i] = i;
    FOR(i, 2, sqrt(1e7)) if (spf[i] == i) for (int j = i * i; j <= 1e7; j += i) spf[j] = i;
    FOR(i, 2, 1e7) if (spf[i] == i) primes.push_back(i);

    primes.push_back(1e7 + 19);
}

vector<int> Factor(int x)
{
    vector<int> f;

    while (x > 1)
    {
        int p = spf[x];
        while (x % p == 0) x /= p;
        f.push_back(p);
    }

    if (x > 1) f.push_back(x);
    return f;
}

void Init()
{
    FOR(i, 1, sz(primes))
    {
        int id = bkId[i] = (i - 1) / BK + 1;
        if (!bkL[id]) bkL[id] = i;
        bkR[id] = i;

        avail[id] = bkR[id] - bkL[id] + 1;
    }

    FOR(i, 1, n)
    {
        f[i] = Factor(a[i]);
        for (auto &p : f[i]) p = GetId(p);
    }
}

void Update(int i, int delta)
{
    for (auto &p : f[i])
    {
        int id = bkId[p];
        cnt[p] += delta, bkCnt[id] += delta;

        if (!bkCnt[id]) avail[id]++;
        if (bkCnt[id] == 1 && delta == 1) avail[id]--;
    }
}

int Get()
{
    FOR(id, 1, bkId[sz(primes)]) if (avail[id]) FOR(i, bkL[id], bkR[id]) if (!cnt[i]) return i;
    return 0;
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    cin >> n >> q;
    FOR(i, 1, n) cin >> a[i];

    Sieve();
    Init();

    FOR(i, 1, q) qr[i].Input(i);
    sort(qr + 1, qr + q + 1);

    int l = 1, r = 0;
    FOR(i, 1, q)
    {
        while (r < qr[i].r) Update(++r, 1);
        while (r > qr[i].r) Update(r--, -1);
    
        while (l > qr[i].l) Update(--l, 1);
        while (l < qr[i].l) Update(l++, -1);
    
        res[qr[i].id] = primes[Get() - 1];
    }

    FOR(i, 1, q) cout << res[i] << '\n';

    return 0;
}