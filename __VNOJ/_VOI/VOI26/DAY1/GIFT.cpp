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
#define name "GIFT"

using ll = long long;
using ii = pair<int, int>;

template <class T> bool maxi(T &x, T const &y) { return x < y ? x = y, 1 : 0; }
template <class T> bool mini(T &x, T const &y) { return x > y ? x = y, 1 : 0; }

int const N = 1e5 + 5;

int n, q;
int w[N], s[N];

namespace Sub1
{
    bool CheckSub()
    {
        FOR(i, 1, n) if (s[i] != 1) return false;
        return true;
    }

    ll pre[N];

    void Process()
    {
        sort(w + 1, w + n + 1);
        FOR(i, 1, n) pre[i] = pre[i - 1] + w[i];

        while (q--)
        {
            int type, m, k, t;
            cin >> type >> m >> k;

            int idx = upper_bound(pre + 1, pre + n + 1, m) - pre - 1;
            idx /= k;

            if (type == 1)
            {
                cin >> t;
                cout << (idx >= t) << '\n';
            }
            else cout << idx << '\n';
        }
    }
}

namespace Sub3
{
    bool CheckSub() { return true; }

    int id[N];

    void Process()
    {
        FOR(i, 1, n) id[i] = i;
        sort(id + 1, id + n + 1, [](int i, int j) { return w[i] < w[j]; });

        while (q--)
        {
            int type, m, k, t;
            cin >> type >> m >> k;

            auto Check = [=](int t)
            {
                if (k > n) return false;
                ll sum = 0, cnt = 1LL * k * t;

                FOR(j, 1, n)
                {
                    int i = id[j];
                    int x = min({(ll)t, (ll)s[i], cnt});

                    cnt -= x;
                    sum += 1LL * x * w[i];

                    if (sum > m) return false;
                    if (!cnt) return true;
                }

                return false;
            };

            int l = 0, r = n * 1e5;
            int mx = 0;

            while (l <= r)
            {
                int mid = l + r >> 1;
                if (Check(mid)) mx = mid, l = mid + 1;
                else r = mid - 1;
            }

            if (type == 1)
            {
                cin >> t;
                cout << (mx >= t) << '\n';
            }
            else cout << mx << '\n';
        }
    }
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    freopen(name".inp", "r", stdin);
    freopen(name".out", "w", stdout);

    cin >> n >> q;
    FOR(i, 1, n) cin >> w[i];
    FOR(i, 1, n) cin >> s[i];

    if (Sub1::CheckSub()) return Sub1::Process(), 0;
    if (Sub3::CheckSub()) return Sub3::Process(), 0;

    return 0;
}