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

int const N = 5e5 + 5;

int n, x;

int d[N];
int a[N], b[N];

int pos;
ll pre[N];

void Init()
{
    FOR(i, 1, n) b[i] = a[i];
    FOR(i, 1, n / 2) if (b[i] < b[n - i + 1]) swap(b[i], b[n - i + 1]);

    ll f = x;
    FOR(i, 1, n)
    {
        if (f < d[i])
        {
            pos = i - 1;
            return;
        }

        f += b[i] - d[i];
    }

    pos = n;
}

ll Get(int l, int r)
{
    if (l > r) return 0;
    return pre[r] - pre[l - 1];
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    cin >> n >> x;
    FOR(i, 1, n) cin >> d[i];
    FOR(i, 1, n) cin >> a[i];

    Init();

    priority_queue<int> pq;
    int cnt = 0;

    FOR(i, 1, n) pre[i] = pre[i - 1] + a[i] - d[i];

    ll f = x;
    FOR(i, 1, pos)
    {
        int idx = n - i + 1;
        while (!pq.empty() && f < d[i]) f += pq.top(), pq.pop(), cnt++;

        f += a[i] - d[i];
        if (i <= n / 2 && a[idx] > a[i]) pq.push(a[idx] - a[i]);

        while (n / 2 < idx && idx <= pos && !pq.empty() && f + Get(i + 1, idx - 1) < d[idx]) f += pq.top(), pq.pop(), cnt++;
    }

    cout << pos << ' ' << cnt;

    return 0;
}