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
int const BASE = 256;
int const NMOD = 2;
int const MODS[] = {(int)1e9 + 2277, (int)1e9 + 5277};

int pw[NMOD][N];

struct Hash
{
    int x[NMOD];
    
    Hash() { memset(x, 0, sizeof x); }
    bool operator == (Hash const other) const
    {
        REP(k, NMOD) if (x[k] != other.x[k]) return false;
        return true;
    }
};

Hash Add(Hash a, Hash b, int lenA)
{
    Hash res;
    REP(k, NMOD) res.x[k] = (a.x[k] + 1LL * pw[k][lenA] * b.x[k]) % MODS[k];
    return res;
}

struct SegmentTree
{
    vector<Hash> t;
    vector<int> len;
    int n;

    void Build(int v, int l, int r, string &s)
    {
        len[v] = r - l + 1;
        if (l == r)
        {
            t[v].x[0] = t[v].x[1] = s[l];
            return;
        }

        int mid = l + r >> 1;
        Build(v << 1, l, mid, s);
        Build(v << 1 | 1, mid + 1, r, s);

        t[v] = Add(t[v << 1], t[v << 1 | 1], len[v << 1]);
    }

    SegmentTree(int _n = 0)
    {
        n = _n;
        t.assign(4 * n, Hash());
        len.assign(4 * n, 0);
    }

    void Update(int v, int l, int r, int pos, int val)
    {
        if (l == r)
        {
            t[v].x[0] = t[v].x[1] = val;
            return;
        }

        int mid = l + r >> 1;
        if (pos <= mid) Update(v << 1, l, mid, pos, val);
        else Update(v << 1 | 1, mid + 1, r, pos, val);

        t[v] = Add(t[v << 1], t[v << 1 | 1], len[v << 1]);
    }

    Hash Get(int v, int l, int r, int left, int right)
    {
        if (l > right || r < left) return Hash();
        if (left <= l && right >= r) return t[v];

        int mid = l + r >> 1;
        Hash hs1 = Get(v << 1, l, mid, left, right);
        Hash hs2 = Get(v << 1 | 1, mid + 1, r, left, right);

        return Add(hs1, hs2, max(0, mid - max(l, left) + 1));
    }

    void Update(int pos, int val) { Update(1, 1, n, pos, val); }
    Hash Get(int l, int r) { return Get(1, 1, n, l, r); }
};

int n, q;
string s, rs;

SegmentTree it1, it2;

void Init()
{
    rs = s;
    reverse(all(rs));

    s = " " + s;
    rs = " " + rs;

    REP(k, NMOD)
    {
        pw[k][0] = 1;
        FOR(i, 1, n) pw[k][i] = 1LL * pw[k][i - 1] * BASE % MODS[k];
    }
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    cin >> n >> q >> s;
    Init();

    it1 = it2 = SegmentTree(n);
    it1.Build(1, 1, n, s);
    it2.Build(1, 1, n, rs);

    while (q--)
    {
        int type, l, r;
        char ch;

        cin >> type >> l;
        if (type == 1)
        {
            cin >> ch;
            it1.Update(l, ch);
            it2.Update(n - l + 1, ch);
        }
        else
        {
            cin >> r;
            cout << (it1.Get(l, r) == it2.Get(n - r + 1, n - l + 1) ? "YES\n" : "NO\n");
        }
    }

    return 0;
}