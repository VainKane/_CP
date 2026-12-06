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

int n, k, l, r;

ll pre[N];
ll dp[2][N];

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    cin >> n >> k >> l >> r;
    FOR(i, 1, n)
    {
        int x; cin >> x;
        pre[i] = pre[i - 1] + x;
    }

    bool cur = 1;
    FOR(p, 1, k)
    {
        cur ^= 1;
        memset(dp[cur], -0x3f, (n + 1) * sizeof(ll));

        deque<int> dq;
        int j = 0;

        FOR(i, 1, n)
        {
            for (; j <= i - l; j++)
            {
                while (!dq.empty() && dp[!cur][dq.back()] - pre[dq.back()] <= dp[!cur][j] - pre[j]) dq.pop_back();
                dq.push_back(j);
            }

            while (!dq.empty() && dq.front() < i - r) dq.pop_front();

            dp[cur][i] = dp[cur][i - 1];
            if (!dq.empty()) maxi(dp[cur][i], dp[!cur][dq.front()] + pre[i] - pre[dq.front()]);
        }
    }
    
    cout << dp[cur][n];

    return 0;
}