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

struct Node
{
    int child[2];
    int mx;
    Node() { child[0] = child[1] = mx = 0; }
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

    void Add(int x, int idx)
    {
        int u = 0;
        FORD(i, 29, 0)
        {
            int k = BIT(i, x);
            if (!t[u].child[k]) t[u].child[k] = ++timer;

            u = t[u].child[k];
            maxi(t[u].mx, idx);
        }
    }

    int Get(int s, int l)
    {
        int res = 0, u = 0;
        FORD(i, 29, 0)
        {
            int k = BIT(i, s);

            int v = t[u].child[k ^ 1];
            if (v && t[v].mx >= l)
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

Trie trie;
int res[N];

vector<ii> qr[N];

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    cin >> n >> q;
    FOR(i, 1, n) cin >> a[i], pre[i] = pre[i - 1] ^ a[i];
    FOR(i, 1, q)
    {
        int l, r;
        cin >> l >> r;
        qr[r].push_back({l, i});
    }

    trie = Trie(n);

    FOR(i, 1, n)
    {
        trie.Add(a[i], i);
        for (auto &p : qr[i]) res[p.S] = trie.Get(pre[i] ^ pre[p.F - 1], p.F);
    }

    FOR(i, 1, q) cout << res[i] << '\n';

    return 0;
}