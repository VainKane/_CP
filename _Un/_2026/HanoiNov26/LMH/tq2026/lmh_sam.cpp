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

int n, m;
ii a[N];

vector<int> id[2 * N];

void Compress()
{
    vector<int> vals;

    FOR(i, 1, n) vals.push_back(a[i].F), vals.push_back(a[i].S);
    sort(all(vals));
    vals.erase(unique(all(vals)), vals.end());

    #define GetId(x) (lower_bound(all(vals), (x)) - vals.begin() + 1)

    FOR(i, 1, n) a[i].F = GetId(a[i].F), a[i].S = GetId(a[i].S);
    m = sz(vals);
}

bool Check(int k)
{
    priority_queue<int, vector<int>, greater<int>> pq;

    FOR(i, 1, m)
    {
        for (auto &j : id[i]) pq.push(j);
        REP(haha, k)
        {
            if (pq.empty()) break;
            if (pq.top() < i) return false;
            pq.pop();
        }
    }

    return pq.empty();
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    int t; cin >> t;
    while (t--)
    {
        cin >> n;
        FOR(i, 1, n) cin >> a[i].F >> a[i].S;

        sort(a + 1, a + n + 1);
        Compress();

        FOR(i, 1, m) id[i].clear();
        FOR(i, 1, n) id[a[i].F].push_back(a[i].S);

        int l = 1, r = n;
        int res = n;

        while (l <= r)
        {
            int mid = l + r >> 1;
            if (Check(mid)) res = mid, r = mid - 1;
            else r = mid - 1;
        }

        cout << res << '\n';
    }

    return 0;
}