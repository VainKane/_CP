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

vector<ii> a[3];

vector<ii> GetPath(int p, int q)
{
    vector<ii> res;

    while (true)
    {
        if (p == 0 || q == 0 || p == q) break;
        if (p > q) res.push_back({1, (p - 1) / q}), p %= q;
        else if (p < q) res.push_back({0, (q - 1) / p}), q %= p;
    }

    return res;
}

vector<ii> LCA(vector<ii> &a, vector<ii> &b)
{
    vector<ii> res;

    REP(i, min(sz(a), sz(b)))
    {
        if (a[i].F != b[i].F) break;
        if (a[i].S == b[i].S) res.push_back(a[i]);
        else
        {
            res.push_back({a[i].F, min(a[i].S, b[i].S)});
            break;
        }
    }

    return res;
}

int Depth(vector<ii> a)
{
    int res = 0;
    for (auto &p : a) res += p.S;
    return res;
}

int Dist(vector<ii> &u, vector<ii> &v) { return Depth(u) + Depth(v) - 2 * Depth(LCA(u, v)); }

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    REP(i, 3)
    {
        int x, y;
        cin >> x >> y;
        a[i] = GetPath(x, y);
    }

    cout << (1LL * Dist(a[0], a[1]) + Dist(a[1], a[2]) + Dist(a[2], a[0])) / 2;

    return 0;
}