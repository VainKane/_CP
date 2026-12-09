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
#define name "TRANSPORT"

using ll = long long;
using ii = pair<int, int>;

template <class T> bool maxi(T &x, T const &y) { return x < y ? x = y, 1 : 0; }
template <class T> bool mini(T &x, T const &y) { return x > y ? x = y, 1 : 0; }

int const N = 1e5 + 5;
int const oo = 1e9 + 9;

int n, m;
vector<int> adj[N];
int x[N], y[N];

namespace Sub1
{
    bool CheckSub()
    {
        if (n > 20 || m > 20) return false;
        FOR(u, 1, n)
        {
            if (sz(adj[u]) > 2) return false;
            if (sz(adj[u]) == 1 && u != 1 && u != n) return false;
            for (auto &v : adj[u]) if (abs(u - v) > 1) return false;
        }

        return true;
    }

    int cnt[N];

    void Process()
    {
        FOR(i, 1, m) if (x[i] > y[i]) swap(x[i], y[i]);

        int res = oo;
        FOR(u, 1, n) FOR(v, u + 1, n) REP(mask, MK(m)) if (__builtin_popcount(mask) < res)
        {
            memset(cnt, 0, n * sizeof(int));
            REP(i, m)
            {
                if (BIT(i, mask))
                {
                    int l = min(x[i + 1], u), r = max(x[i + 1], u);
                    FOR(j, l, r - 1) cnt[j]++;

                    l = min(y[i + 1], v), r = max(y[i + 1], v);
                    FOR(j, l, r - 1) cnt[j]++;
                }
                else FOR(j, x[i + 1], y[i + 1] - 1) cnt[j]++;
            }

            mini(res, max(__builtin_popcount(mask), *max_element(cnt + 1, cnt + n)));
        }

        cout << res;
    }
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    // freopen(name".inp", "r", stdin);
    // freopen(name".out", "w", stdout);

    cin >> n >> m;
    FOR(i, 2, n)
    {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    FOR(i, 1, m) cin >> x[i] >> y[i];

    if (Sub1::CheckSub()) return Sub1::Process(), 0;

    return 0;
}