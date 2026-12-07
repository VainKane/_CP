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

int const N = 1009;
int const M = 1e6 + 5;

int n;
int a[N];

int spf[M];
vector<ii> f[N];

map<ll, int> cnt;

void Sieve()
{
    FOR(i, 1, 1e6) spf[i] = i;
    FOR(i, 2, sqrt(1e6)) if (spf[i] == i) for (int j = i * i; j <= 1e6; j += i) if (spf[j] == j) spf[j] = i;
}

void Factor(int x, vector<ii> &res)
{
    while (x > 1)
    {
        int p = spf[x];

        res.push_back({p, 0});
        while (x % p == 0) x /= p, res.back().S++;

        res.back().S %= 4;
        if (!res.back().S) res.pop_back();
    }
}

vector<ii> Merge(vector<ii> &a, vector<ii> &b)
{
    vector<ii> res;

    int i = 0, j = 0;
    while (i < sz(a) || j < sz(b))
    {
        if (i < sz(a) && (j == sz(b) || a[i].F <= b[j].F))
        {
            res.push_back(a[i]);
            if (j < sz(b) && a[i].F == b[j].F) res.back().S += b[j].S, j++;
            i++;
        }
        else res.push_back(b[j++]);

        res.back().S %= 4;
        if (!res.back().S) res.pop_back();
    }

    return res;
}

vector<ii> Other(vector<ii> const &a)
{
    vector<ii> res = a;
    for (auto &p : res) p.S = 4 - p.S;
    return res;
}

ll Get(vector<ii> const &v)
{
    ll val = 1;
    for (auto &p : v) REP(haha, p.S)
    {
        val *= p.F;
        if (val > 1e12) return 0;
    }

    return val;
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    cin >> n;
    FOR(i, 1, n) cin >> a[i];

    Sieve();
    FOR(i, 1, n) Factor(a[i], f[i]);
    
    ll res = 0;
    FOR(i, 1, n)
    {
        FOR(j, i + 1, n)
        {
            ll val = Get(Other(Merge(f[i], f[j])));
            if (val && cnt.count(val)) res += cnt[val];
        }
        FOR(j, 1, i - 1) cnt[Get(Merge(f[i], f[j]))]++;
    }

    cout << res;

    return 0;
}