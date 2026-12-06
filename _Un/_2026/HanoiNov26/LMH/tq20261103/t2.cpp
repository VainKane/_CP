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

int const N = 1e6 + 5;

struct Data
{
    int a, b, c, d;
    void Input() { cin >> a >> b >> c >> d; }
    bool operator < (Data const other) const { return d < other.d; }
};

int n;
Data a[N];
ll s = 0;

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    cin >> n;
    FOR(i, 1, n) a[i].Input(), s += a[i].a;

    FOR(i, 1, n) if (a[i].d > s) a[i].d = s;
    sort(a + 1, a + n + 1);
    a[n + 1].d = s;

    ll res = 0;
    FOR(i, 1, n) res += 1LL * a[i].a * a[i].b;

    priority_queue<ii> pq;
    FOR(i, 1, n)
    {
        pq.push({a[i].b - a[i].c, a[i].a});
        int sp = a[i + 1].d - a[i].d;
 
        while (!pq.empty() && sp)
        {
            auto node = pq.top();
            pq.pop();

            int t = min(node.S, sp);
            sp -= t, node.S -= t;

            res -= 1LL * t * node.F;
            if (node.S) pq.push(node);
        }
    }

    cout << res;

    return 0;
}