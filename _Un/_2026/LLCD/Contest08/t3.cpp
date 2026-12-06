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

int const N = 3e6 + 5;
int const oo = 1e9 + 9;

int n, x;
ll v;

ll pre[N];

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    cin >> n >> v;
    FOR(i, 1, n) cin >> x, pre[i] = pre[i - 1] + x;

    int res = oo;
    deque<int> dq = {0};

    FOR(i, 1, n)
    {
        while (!dq.empty() && pre[i] - pre[dq.front()] >= v)
        {
            mini(res, i - dq.front());
            dq.pop_front();
        }

        while (!dq.empty() && pre[dq.back()] >= pre[i]) dq.pop_back();
        dq.push_back(i);
    }

    cout << (res != oo ? res : -1);

    return 0;
}