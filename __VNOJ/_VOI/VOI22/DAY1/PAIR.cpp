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
#define name "PAIR"

using ll = long long;
using ii = pair<int, int>;

template <class T> bool maxi(T &x, T const &y) { return x < y ? x = y, 1 : 0; }
template <class T> bool mini(T &x, T const &y) { return x > y ? x = y, 1 : 0; }

int const N = 2009;
int const M = N * N + N;

int n, d;
int a[N];

vector<int> s, vals;
int iniCnt[M], cnt[M];
vector<int> id[M];

int GetId(int x)
{
    int id = lower_bound(all(vals), x) - vals.begin() + 1;
    return vals[id - 1] == x ? id : 0;
}

void Compress()
{
    FOR(i, 1, n) vals.push_back(a[i]);
    vals.insert(vals.end(), all(s));

    sort(all(vals));
    vals.erase(unique(all(vals)), vals.end());

    FOR(i, 1, n) a[i] = GetId(a[i]);
    for (auto &x : s) x = GetId(x);
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    freopen(name".inp", "r", stdin);
    freopen(name".out", "w", stdout);

    cin >> n >> d;
    FOR(i, 1, n) cin >> a[i];

    sort(a + 1, a + n + 1);
    FOR(i, 1, n) FOR(j, i + 1, n) s.push_back({a[i] + a[j]});

    sort(all(s));
    s.erase(unique(all(s)), s.end());

    Compress();
    FOR(i, 1, n) FOR(j, i + 1, n)
    {
        int idx = GetId(vals[a[i] - 1] + vals[a[j] - 1]);
        id[idx].push_back(a[i]);
        if (idx > 1 && d && vals[idx - 1] == vals[idx - 2] + 1) id[idx - 1].push_back(a[i]);
    }

    FOR(i, 1, n) cnt[a[i]]++;
    FOR(i, 1, n) iniCnt[a[i]] = cnt[a[i]];

    int res = 0;
    for (auto &sum : s)
    {
        if (sz(id[sum]) < res) continue;

        sort(all(id[sum]));
        id[sum].erase(unique(all(id[sum])), id[sum].end());

        int haha = 0;
        vector<int> lol;
        lol.reserve(sz(id[sum]));

        for (auto &x : id[sum])
        {
            if (d)
            {
                int idx = GetId(vals[sum - 1] - vals[x - 1] + 1);
                int k = x == idx ? cnt[x] / 2 : min(cnt[x], cnt[idx]);
                cnt[x] -= k, cnt[idx] -= k, haha += k;
                lol.push_back(idx);
            }

            int idx = GetId(vals[sum - 1] - vals[x - 1]);
            int k = x == idx ? cnt[x] / 2 : min(cnt[x], cnt[idx]);

            cnt[x] -= k, cnt[idx] -= k, haha += k;
            lol.push_back(idx);
        }

        for (auto &x : id[sum]) cnt[x] = iniCnt[x];
        for (auto &x : lol) cnt[x] = iniCnt[x];
        maxi(res, haha);
    }

    cout << res;

    return 0;
}