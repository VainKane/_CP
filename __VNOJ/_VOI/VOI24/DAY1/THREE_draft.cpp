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
#define name "THREE"

using ll = long long;
using ii = pair<int, int>;

template <class T> bool maxi(T &x, T const &y) { return x < y ? x = y, 1 : 0; }
template <class T> bool mini(T &x, T const &y) { return x > y ? x = y, 1 : 0; }

int const N = 2009;

struct Node
{
    ll x[3];
    Node() { memset(x, 0, sizeof x); }

    Node operator + (Node const other) const
    {
        Node res;
        int i = 0, j = 0;

        REP(k, 3)
        {
            if (i < 3 && (j == 3 || x[i] > other.x[j])) res.x[k] = x[i++];
            else res.x[k] = other.x[j++];
        }

        return res;
    }
};

struct SegmentTree
{
    vector<Node> t;
    int n;

    void Build(int v, int l, int r, ll a[])
    {
        if (l == r)
        {
            t[v].x[0] = a[l];
            return;
        }

        int mid = l + r >> 1;
        Build(v << 1, l, mid, a);
        Build(v << 1 | 1, mid + 1, r, a);

        t[v] = t[v << 1] + t[v << 1 | 1];
    }

    SegmentTree(int _n = 0, ll a[] = {})
    {
        n = _n;
        t.assign(4 * n, Node());
        if (n) Build(1, 1, n, a);
    }

    void Update(int v, int l, int r, int pos, ll val)
    {
        if (l == r)
        {
            t[v].x[0] += val;
            return;
        }

        int mid = l + r >> 1;
        if (pos <= mid) Update(v << 1, l, mid, pos, val);
        else Update(v << 1 | 1, mid + 1, r, pos, val);

        t[v] = t[v << 1] + t[v << 1 | 1];
    }

    void Update(int pos, ll val) { Update(1, 1, n, pos, val); }
};

int n, m, q;
int x[N], y[N], w[N];

int a[N][N];
ll sumR[N], sumC[N];

ll sumCxR[N], sumRxC[N];

SegmentTree itR, itC;
SegmentTree itCxR[N], itRxC[N];

void Compress()
{
    vector<int> vals;
    FOR(i, 1, n) vals.push_back(x[i]), vals.push_back(y[i]);

    sort(all(vals));
    vals.erase(unique(all(vals)), vals.end());

    FOR(i, 1, n)
    {
        x[i] = lower_bound(all(vals), x[i]) - vals.begin() + 1;
        y[i] = lower_bound(all(vals), y[i]) - vals.begin() + 1;
    }

    m = sz(vals);
}

void Init()
{
    Compress();
    FOR(i, 1, m) memset(a[i], 0, (m + 1) * sizeof(int));
    FOR(i, 1, n) a[x[i]][y[i]] = w[i];
    
    FOR(i, 1, m)
    {
        sumR[i] = sumC[i] = 0;
        FOR(j, 1, n)
        {
            if (x[j] == i) sumR[i] += w[j];
            if (y[j] == i) sumC[i] += w[j];
        }
    }

    itR = SegmentTree(m, sumR), itC = SegmentTree(m, sumC);
    FOR(i, 1, m)
    {
        FOR(j, 1, m) sumCxR[j] = sumC[j] - a[i][j];
        FOR(j, 1, m) sumRxC[j] = sumR[j] - a[j][i];
    
        itCxR[i] = SegmentTree(m, sumCxR);
        itRxC[i] = SegmentTree(m, sumRxC);
    }
}

ll Solve()
{
    ll res = 0;

    maxi(res, itC.t[1].x[0] + itC.t[1].x[1] + itC.t[1].x[2]);
    maxi(res, itR.t[1].x[0] + itR.t[1].x[1] + itR.t[1].x[2]);
    FOR(i, 1, m)
    {
        maxi(res, sumR[i] + itCxR[i].t[1].x[0] + itCxR[i].t[1].x[1]);
        maxi(res, sumC[i] + itRxC[i].t[1].x[0] + itRxC[i].t[1].x[1]);
    }

    return res;
}

void Update(int idx, ll val)
{
    itR.Update(x[idx], val), itC.Update(y[idx], val);
    sumR[x[idx]] += val, sumC[y[idx]] += val;
    FOR(i, 1, m)
    {
        if (i != x[idx]) itCxR[i].Update(y[idx], val);
        if (i != y[idx]) itRxC[i].Update(x[idx], val);
    }
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    freopen(name".inp", "r", stdin);
    freopen(name".out", "w", stdout);

    int t; cin >> t;
    while (t--)
    {
        cin >> n >> n >> q;
        FOR(i, 1, n) cin >> x[i] >> y[i] >> w[i];

        Init();
        cout << Solve() << '\n';

        while (q--)
        {
            int idx;
            ll val;
            cin >> idx >> val;

            Update(idx, val);
            cout << Solve() << '\n';
            Update(idx, -val);
        }
    }

    return 0;
}