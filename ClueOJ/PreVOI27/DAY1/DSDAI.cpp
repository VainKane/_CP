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
#define name "DSDAI"

using ll = long long;
using ii = pair<int, int>;

template <class T> bool maxi(T &x, T const &y) { return x < y ? x = y, 1 : 0; }
template <class T> bool mini(T &x, T const &y) { return x > y ? x = y, 1 : 0; }

int const N = 3e5 + 5;
int const MOD = 1e9 + 7;
int const oo = 1e9 + 9;

void Add(int &x, int const &y)
{
    x += y;
    if (x >= MOD) x -= MOD;
}

struct SegmentTree
{
    vector<int> t[2], lz[2];
    vector<int> sz;
    int n;

    void Build(int v, int l, int r, int a[], int b[])
    {
        sz[v] = r - l + 1;
        if (l == r)
        {
            t[0][v] = a[l], t[1][v] = b[l];
            return;
        }

        int mid = l + r >> 1;
        Build(v << 1, l, mid, a, b);
        Build(v << 1 | 1, mid + 1, r, a, b);

        REP(i, 2) t[i][v] = (t[i][v << 1] + t[i][v << 1 | 1]) % MOD;
    }

    SegmentTree(int _n = 0)
    {
        n = _n;
        t[0] = t[1] = lz[0] = lz[1] = sz = vector<int>(4 * n, 0);
    }

    void Lazy(int v)
    {
        REP(type, 2) if (lz[type][v])
        {
            FOR(u, v << 1, v << 1 | 1)
            {
                t[type][u] = (t[type][u] + (ll)lz[type][v] * sz[u]) % MOD;
                Add(lz[type][u], lz[type][v]);
            }

            lz[type][v] = 0;
        }
    }

    void Update(int v, int l, int r, int left, int right, int k, int type)
    {
        if (l > right || r < left) return;
        if ((type != 2 && left <= l && right >= r) || (type == 2 && l == r))
        {
            t[type][v] = (t[type][v] + (ll)k * sz[v]) % MOD;
            Add(lz[type][v], k);

            return;
        }

        Lazy(v);
        int mid = l + r >> 1;

        Update(v << 1, l, mid, left, right, k, type);
        Update(v << 1 | 1, mid + 1, r, left, right, k, type);

        REP(i, 2) t[i][v] = (t[i][v << 1] + t[i][v << 1 | 1]) % MOD;
    }

    int Get(int v, int l, int r, int left, int right, int type)
    {
        if (l > right || r < left) return 0;
        if (left <= l && right >= r) return t[type][v];

        Lazy(v);
        int mid = l + r >> 1;

        int val1 = Get(v << 1, l, mid, left, right, type);
        int val2 = Get(v << 1 | 1, mid + 1, r, left, right, type);

        return (val1 + val2) % MOD;
    }

    void Update(int l, int r, int k, int type)
    {
        if (l < 1 || r > n || l > r) return;
        Update(1, 1, n, l, r, k, type);
    }

    int Get(int l, int r, int type)
    {
        if (l < 1 || r > n || l > r) return 0;
        return Get(1, 1, n, l, r, type);
    }
};

struct Query
{
    int t, l, r, k;

    void Input()
    {
        cin >> t >> l >> r;
        if (t < 5) cin >> k;
    }
};

int n, q;
int a[N], b[N];

Query qr[N];

namespace Sub1
{
    bool CheckSub() { return n <= 5000 && q <= 5000; }

    ll aa[N];
    void Process()
    {
        FOR(i, 1, n) aa[i] = a[i];
        FOR(id, 1, q)
        {
            int t = qr[id].t, l = qr[id].l, r = qr[id].r, k = qr[id].k;

            if (t == 1) FOR(i, l, r) aa[i] += k;
            if (t == 2) FOR(i, l, r) Add(b[i], k);
            if (t == 3) FOR(i, l, r) b[i] = (b[i] + (ll)k * (aa[i] % MOD)) % MOD;
            if (t == 4)
            {
                ll mn = *min_element(aa + l, aa + r + 1);
                FOR(i, l, r) if (aa[i] == mn) Add(b[i], k);
            }
            
            if (t == 5)
            {
                int res = 0;
                FOR(i, l, r) res = (res + aa[i]) % MOD;
                cout << res << '\n';
            }

            if (t == 6)
            {
                int res = 0;
                FOR(i, l, r) Add(res, b[i]);
                cout << res << '\n';
            }
        }
    }
}

namespace Sub2
{
    bool CheckSub()
    {
        FOR(i, 1, q) if (qr[i].t == 3 || qr[i].t == 4) return false;
        return true;
    }

    SegmentTree it;

    void Process()
    {
        it = SegmentTree(n);
        it.Build(1, 1, n, a, b);

        FOR(id, 1, q)
        {
            int t = qr[id].t, l = qr[id].l, r = qr[id].r, k = qr[id].k;

            if (t < 5) cin >> k;
            if (t < 3) it.Update(l, r, k, t - 1);
            if (t == 3) it.Update(l, r, (ll)it.t[0][1] * k % MOD, 1);
            if (t >= 5) cout << it.Get(l, r, t - 5) << '\n';
        }
    }
}

namespace Sub3
{
    bool CheckSub()
    {
        FOR(i, 1, q)
        {
            if (qr[i].t > 4) continue;
            if (qr[i].t == 4) return false;
            if (qr[i].l != 1 || qr[i].r != n) return false;
        }

        return true;
    }

    int preA[N], preB[N];

    int sumA = 0, sumB = 0;
    int sumAK = 0, sumK = 0;

    int Get(int l, int r, int pre[]) { return (pre[r] - pre[l - 1] + MOD) % MOD; }

    void Process()
    {
        FOR(i, 1, n)
        {
            preA[i] = (preA[i - 1] + a[i]) % MOD;
            preB[i] = (preB[i - 1] + b[i]) % MOD;
        }

        FOR(i, 1, q)
        {
            int t = qr[i].t, l = qr[i].l, r = qr[i].r, k = qr[i].k;

            if (t == 1) Add(sumA, k);
            if (t == 2) Add(sumB, k);
            if (t == 3) Add(sumK, k), sumAK = (sumAK + (ll)sumA * k) % MOD;
        
            if (t == 5) cout << (Get(l, r, preA) + sumA * (r - l + 1LL)) % MOD << '\n';
            if (t == 6) cout << (Get(l, r, preB) + (r - l + 1LL) * (sumB + sumAK) + (ll)sumK * Get(l, r, preA)) % MOD << '\n';
        }
    }
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    cin >> n >> q;
    FOR(i, 1, n) cin >> a[i];
    FOR(i, 1, n) cin >> b[i];

    FOR(i, 1, q) qr[i].Input();

    if (Sub1::CheckSub()) return Sub1::Process(), 0;
    if (Sub2::CheckSub()) return Sub2::Process(), 0;
    if (Sub3::CheckSub()) return Sub3::Process(), 0;

    return 0;
}