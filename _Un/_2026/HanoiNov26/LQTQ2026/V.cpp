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
int const M = 1e7 + 36;
int const P = 670000;

struct SegmentTree
{
    vector<int> t;
    int n;

    SegmentTree(int _n = 0)
    {
        n = _n;
        t = vector<int>(4 * n, 0);
    }

    void Update(int v, int l, int r, int pos, int val)
    {
        if (l == r)
        {
            t[v] = val;
            return;
        }

        int mid = l + r >> 1;
        if (pos <= mid) Update(v << 1, l, mid, pos, val);
        else Update(v << 1 | 1, mid + 1, r, pos, val);

        t[v] = min(t[v << 1], t[v << 1 | 1]);
    }

    int Get(int v, int l, int r, int val)
    {
        if (t[v] >= val) return 0;
        if (l == r) return l;

        int mid = l + r >> 1;

        int pos = Get(v << 1, l, mid, val);
        if (pos) return pos;
        return Get(v << 1 | 1, mid + 1, r, val);
    }

    void Update(int pos, int val) { Update(1, 1, n, pos, val); }
    int Get(int val) { return Get(1, 1, n, val); }
};

int n, q;
int a[N];

int spf[M];
vector<int> primes;

vector<ii> qr[N];

int res[N];
SegmentTree it;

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

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    cin >> n >> q;
    FOR(i, 1, n) cin >> a[i];

    FOR(i, 1, q)
    {
        int l, r;
        cin >> l >> r;
        qr[r].push_back({l, i});
    }

    Sieve();
    it = SegmentTree(sz(primes));

    FOR(i, 1, n)
    {
        vector<int> f = Factor(a[i]);
        for (auto &p : f) it.Update(GetId(p), i);
        for (auto &qu : qr[i]) res[qu.S] = primes[it.Get(qu.F) - 1];
    }

    FOR(i, 1, q) cout << res[i] << '\n';

    return 0;
}