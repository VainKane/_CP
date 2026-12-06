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
int const LOG = 60;

int n, timer;

struct Node
{
    int c[2], cnt;
    Node() { c[0] = c[1] = cnt = 0; }
};

struct Trie
{
    vector<Node> t;
    int n, timer;

    Trie(int _n = 0)
    {
        n = _n, timer = 0;
        t.assign(n * LOG * 2 + 5, Node());
    }

    void Add(ll x)
    {
        int u = 0;
        FORD(i, LOG, 0)
        {
            bool k = BIT(i, x);
            t[u].c[k] = t[u].c[k] ? t[u].c[k] : ++timer;

            u = t[u].c[k];
            t[u].cnt++;
        }
    }

    ll Get(ll val, ll x)
    {
        int u = 0;
        ll res = 0;

        FORD(i, LOG, 0)
        {
            bool k = BIT(i, x), j = BIT(i, val);
            if (k) res += t[t[u].c[j]].cnt;

            if (!t[u].c[j ^ k]) break;
            u = t[u].c[j ^ k];
        }

        return res;
    }
};

ll k;
ll a[N], b[N];
Trie trie;

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    int ts; cin >> ts;
    while (ts--)
    {
        cin >> n >> k;
        FOR(i, 1, n) cin >> a[i];
        FOR(i, 1, n) cin >> b[i];

        trie = Trie(n);
        FOR(i, 1, n) trie.Add(a[i]);

        ll l = 0, r = MK(LOG + 1) - 1;
        ll res = l;

        while (l <= r)
        {
            ll mid = l + r >> 1;
            
            ll cnt = 0;
            FOR(i, 1, n)
            {
                cnt += trie.Get(b[i], mid);
                if (cnt >= k) break;
            }

            if (cnt < k) res = mid, l = mid + 1;
            else r = mid - 1;
        }

        cout << res << '\n';
    }

    return 0;
}