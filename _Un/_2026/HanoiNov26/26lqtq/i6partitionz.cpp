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

int n, m, k;
int a[N], b[N];

vector<int> add_numbers(vector<int> _a, int _k, int _m)
{
    n = sz(_a), m = _m, k = _k;
    FOR(i, 1, n) a[i] = _a[i - 1];

    priority_queue<ll, vector<ll>, greater<ll>> pq;
    FOR(i, 1, k) pq.push(0);

    FOR(i, 1, n)
    {
        ll x = pq.top(); pq.pop();
        x += a[i];
        pq.push(x);
    }

    FOR(i, 1, k) b[i] = pq.top(), pq.pop();

    vector<int> res;
    FOR(i, 1, k) if (b[i] != b[k]) res.push_back(b[k] - b[i]);

    sort(all(res), greater<int>());
    return res;
}

vector<int> find_partition(vector<int> _a, int _k)
{
    n = sz(_a), k = _k;
    FOR(i, 1, n) a[i] = _a[i - 1];

    priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<pair<ll, int>>> pq;
    FOR(i, 1, k) pq.push({0, i});

    vector<int> res(n);
    FOR(i, 1, n)
    {
        ll x = pq.top().F, id = pq.top().S;
        pq.pop();

        pq.push({x + a[i], id});
        res[i - 1] = id - 1;
    }

    return res;
}

#ifdef LOCALONLY
int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    int n, m, k;
    vector<int> a;

    cin >> n >> m >> k;
    a.assign(n, 0);
    REP(i, n) cin >> a[i];
    
    vector<int> b = add_numbers(a, k, m);
    
    b.insert(b.end(), all(a));
    sort(all(b), greater<int>());
    
    for (auto &x : b) cout << x << ' ';
    cout << '\n';

    vector<int> id = find_partition(b, k);
    for (auto &i : id) cout << i + 1 << ' ';

    return 0;
}
#endif // LOCALONLY