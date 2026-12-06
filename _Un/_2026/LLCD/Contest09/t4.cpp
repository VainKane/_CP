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

int const N = 3e5 + 5;
int const oo = 1e9 + 9;
int const BASE = 256;
int const NMOD = 2;
int const MODS[] = {(int)1e9 + 2277, (int)1e9 + 5277};

struct Hash
{
    int x[NMOD];

    Hash() { memset(x, 0, sizeof x); }
    bool operator == (Hash const other) const
    {
        REP(k, NMOD) REP(k, NMOD) if (x[k] != other.x[k]) return false;
        return true;
    };
};

struct SegmentTree
{
    vector<int> t;
    int n;

    SegmentTree(int _n = 0)
    {
        n = _n;
        t.assign(4 * n, 0);
    }

    void Update(int v, int l, int r, int pos, int val)
    {
        if (l == r)
        {
            t[v] += val;
            return;
        }

        int mid = l + r >> 1;
        if (pos <= mid) Update(v << 1, l, mid, pos, val);
        else Update(v << 1 | 1, mid + 1, r, pos, val);

        t[v] = max(t[v << 1], t[v << 1 | 1]);
    }

    int Get(int v, int l, int r, int left, int right)
    {
        if (l > right || r < left || !t[v]) return 0;
        if (l == r) return l;

        int mid = l + r >> 1;
        int pos = Get(v << 1, l, mid, left, right);
        if (pos) return pos;
        return Get(v << 1 | 1, mid + 1, r, left, right);
    }

    void Update(int pos, int val) { Update(1, 1, n, pos, val); }
    int Get(int l, int r)
    {
        if (l > r) return 0;        
        return Get(1, 1, n, l, r);
    }
};

int n;
string s1, s2;

int pw[NMOD][N];
int hs1[NMOD][N], hs2[NMOD][N];

int len[N];
vector<int> id[N];

SegmentTree it;

void Init()
{
    n = sz(s1);
    s2 = s1; reverse(all(s2));
    s1 = " " + s1, s2 = " " + s2;

    REP(k, NMOD)
    {
        pw[k][0] = 1;
        FOR(i, 1, n)
        {
            pw[k][i] = 1LL * pw[k][i - 1] * BASE % MODS[k];
            hs1[k][i] = (hs1[k][i - 1] + 1LL * pw[k][i - 1] * s1[i]) % MODS[k];
            hs2[k][i] = (hs2[k][i - 1] + 1LL * pw[k][i - 1] * s2[i]) % MODS[k];
        }
    }
}

Hash GetHash(int l, int r, int hs[][N])
{
    Hash res;
    REP(k, NMOD)
    {
        int tmp = hs[k][r] - hs[k][l - 1];
        if (tmp < 0) tmp += MODS[k];
        res.x[k] = 1LL * tmp * pw[k][n - l] % MODS[k];
    }

    return res;
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    cin >> s1;
    Init();

    FOR(i, 1, n)
    {
        int l = 1, r = min(i, n - i);
        while (l <= r)
        {
            int mid = l + r >> 1;
            if (GetHash(i - mid + 1, i, hs1) == GetHash(n - i - mid + 1, n - i, hs2)) len[i] = mid, l = mid + 1;
            else r = mid - 1;
        }
    }

    it = SegmentTree(n);
    ii mx = {-1, 0};

    FOR(i, 1, n)
    {
        if (len[i])
        {
            int pos = it.Get(i - len[i] + 1, i - 1);
            if (pos) maxi(mx, {i - pos + 1, pos});

            id[i + len[i]].push_back(i);
            it.Update(i - len[i] + 1, 1);
        }
        for (auto &j : id[i]) it.Update(j - len[j] + 1, -1);
    }

    if (mx.F != -1) REP(i, 2 * mx.F) cout << s1[mx.S + i];
    else cout << -1;

    return 0;
}