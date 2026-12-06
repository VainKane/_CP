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

int const N = 1e5 + 5;

int n, k;
int a[N];

ll dp[2][N], mx[N];

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    cin >> n >> k;
    FOR(i, 1, n) cin >> a[i];

    bool cur = 1;
    memset(dp[cur], -0x3f, sizeof dp[cur]);
    memset(mx, -0x3f, sizeof mx);
    dp[cur][0] = 0;

    REP(haha, k)
    {
        cur ^= 1;
        memset(dp[cur], -0x3f, sizeof dp[cur]);
    
        vector<int> st;
        FOR(i, 1, n)
        {
            dp[cur][i] = dp[cur ^ 1][i - 1];
            while (!st.empty() && a[st.back()] >= a[i])
            {
                maxi(dp[cur][i], mx[st.back()]);
                st.pop_back();
            }

            mx[i] = dp[cur][i];
            dp[cur][i] += a[i];

            if (!st.empty()) maxi(dp[cur][i], dp[cur][st.back()]);
            st.push_back(i);
        }
    }

    cout << dp[cur][n];

    return 0;
}