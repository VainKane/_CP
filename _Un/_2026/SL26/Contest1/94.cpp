#include <bits/stdc++.h>

#pragma GCC optimize("O3,Ofast,unroll-loops")
#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")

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
int const BK = 700;
int bkId[N];

struct Query
{
    int l, r, id;
    void Input(int _id) { cin >> l >> r; id = _id; }
    
    bool operator < (Query const other) const
    {
        if (bkId[l] != bkId[other.l]) return bkId[l] < bkId[other.l];
        return r < other.r;
    }
};

struct Node
{
    int child[2];
    int cnt;

    Node() { child[0] = child[1] = cnt = 0; }
};

struct Trie
{
    vector<Node> t;
    int n, timer;

    Trie(int _n = 0)
    {
        n = _n, timer = 0;
        t.assign(30 * n + 5, Node());
    }

    void Add(int x, int delta)
    {
        int u = 0;
        FORD(i, 29, 0)
        {
            int k = BIT(i, x);
            if (!t[u].child[k]) t[u].child[k] = ++timer;

            u = t[u].child[k];
            t[u].cnt += delta;
        }
    }

    int Get(int s)
    {
        int res = 0, u = 0;
        FORD(i, 29, 0)
        {
            int k = BIT(i, s);

            int v = t[u].child[k ^ 1];
            if (v && t[v].cnt)
            {
                res ^= MK(i); 
                u = v;
            }
            else u = t[u].child[k];
        }

        return res;
    }
};

int n, q;

int a[N], pre[N];
Query qr[N];

Trie trie;
int res[N];

void Init()
{
    FOR(i, 1, n) bkId[i] = (i - 1) / BK + 1;
    sort(qr + 1, qr + q + 1);
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    cin >> n >> q;
    FOR(i, 1, n) cin >> a[i], pre[i] = pre[i - 1] ^ a[i];
    FOR(i, 1, q) qr[i].Input(i);

    Init();
    trie = Trie(n);
    int l = 1, r = 0;

    FOR(i, 1, q)
    {
        while (r < qr[i].r) trie.Add(a[++r], 1);
        while (r > qr[i].r) trie.Add(a[r--], -1);

        while (l > qr[i].l) trie.Add(a[--l], 1);
        while (l < qr[i].l) trie.Add(a[l++], -1);

        res[qr[i].id] = trie.Get(pre[qr[i].r] ^ pre[qr[i].l - 1]);
    }

    FOR(i, 1, q) cout << res[i] << '\n';

    return 0;
}