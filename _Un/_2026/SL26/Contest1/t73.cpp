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

int n;
int a[N];

multiset<int> s, d;
vector<int> res;

void Remove(int x)
{
    auto it = s.find(x);
    int u = -1, v = -1;

    if (it != s.begin())
    {
        it--;
        d.erase(d.find(x - *it)), u = *it;
        it++;
    }

    it++;
    if (it != s.end()) d.erase(d.find(*it - x)), v = *it;
    it--;

    if (u != -1 && v != -1) d.insert(v - u);
    s.erase(it);
}

bool Solve(int xs, int ys)
{
    s.clear(), d.clear();
    int k = ys - xs;

    FOR(i, 1, n) s.insert(a[i]);
    s.erase(s.find(xs)), s.erase(s.find(ys));

    res = {xs, ys};

    int tmp = -1;
    for (auto &x : s)
    {
        if (tmp != -1) d.insert(x - tmp);
        tmp = x;
    }

    int cur = ys;

    while (sz(s) > 2 && *d.begin() != *d.rbegin())
    {
        auto it = s.find(cur + k);
        if (it == s.end()) return false;
        res.push_back(cur += k);
        Remove(cur);
    }

    return !s.empty();
}

void Print()
{
    s.clear();
    FOR(i, 1, n) s.insert(a[i]);
    for (auto &x : res) s.erase(s.find(x));
    
    cout << sz(res) << ' ' << sz(s) << '\n';
    for (auto &x : res) cout << x << ' ';
    cout << '\n';
    for (auto &x : s) cout << x << ' ';

    exit(0);
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    cin >> n;
    FOR(i, 1, n) cin >> a[i];

    sort(a + 1, a + n + 1);

    if (n == 2)
    {
        cout << "1 1\n";
        cout << a[1] << ' ' << a[2];
        return 0;
    }
    
    if (Solve(a[1], a[2])) Print();
    if (Solve(a[1], a[3])) Print();
    if (Solve(a[2], a[3])) Print();

    cout << -1;

    return 0;
}