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

struct Node
{
    int c[2], cnt;
    Node() { c[0] = c[1] = cnt = 0; }
};

int n, timer;

ll k;
ll a[N], b[N];

Node t[2 * LOG * N];
int cur[N];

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

ll Get(ll k)
{
    ll res = 0;

    FORD(i, LOG, 0)
    {
        ll cnt = 0;
        FOR(j, 1, n) if (cur[j] != -1) cnt += t[t[cur[j]].c[BIT(i, b[j])]].cnt;

        bool p = cnt < k;
        if (cnt < k)
        {
            k -= cnt;
            res |= MK(i);
        }

        FOR(j, 1, n) if (cur[j] != -1)
        {
            int &child = t[cur[j]].c[BIT(i, b[j]) ^ p];
            cur[j] = (child ? child : -1);
        }
    }

    return res;
}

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

        FOR(i, 0, timer) t[i] = Node();
        memset(cur, 0, (n + 1) * sizeof(int));
        timer = 0;
        
        FOR(i, 1, n) Add(a[i]);
        cout << Get(k) << '\n';
    }

    return 0;
}