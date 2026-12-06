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

int n, s;

int x[N];
ll p[N];

vector<int> id;

void Init()
{
    int l = 1, r = n;
    while (x[l] < s && x[r] > s)
    {
        if (p[l] >= p[r])
        {
            p[l] += p[r];
            id.push_back(r--);
        }
        else
        {
            p[r] += p[l];
            id.push_back(l++);
        }
    }

    while (l <= n && x[l] < s) id.push_back(l++);
    while (r >= 1 && x[r] > s) id.push_back(r--);

    reverse(all(id));
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    cin >> n >> s;
    FOR(i, 1, n) cin >> x[i] >> p[i];

    Init();

    ll res = 0;
    for (auto &i : id) res += abs(x[i] - s), s = x[i];
    cout << res;

    return 0;
}