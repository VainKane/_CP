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
#define name "DXFC"

using ll = long long;
using ii = pair<int, int>;

template <class T> bool maxi(T &x, T const &y) { return x < y ? x = y, 1 : 0; }
template <class T> bool mini(T &x, T const &y) { return x > y ? x = y, 1 : 0; }

int const N = 4e5 + 5;
int const oo = 1e9 + 9;

int n, m;
int x[N], y[N];

ll f[65];
ll xf[65], yf[65];

int dx[] = {1, 0, -1, 0};
int dy[] = {0, 1, 0, -1};

vector<int> xPos[N], yPos[N];
vector<int> vals;

void Init()
{
    f[0] = f[1] = f[2] = 1;
    FOR(i, 3, 61) f[i] = f[i - 1] + f[i - 2];

    FOR(i, 0, 60)
    {
        int d = i % 4;
        xf[i + 1] = xf[i] + dx[d] * f[i + 1];
        yf[i + 1] = yf[i] + dy[d] * f[i + 1];
    }
}

int GetId(int x)
{
    int id = lower_bound(all(vals), x) - vals.begin() + 1;
    return id <= sz(vals) && vals[id - 1] == x ? id : 0;
}

int Count(int l, int r, vector<int> &a)
{
    if (l > r) return 0;
    return upper_bound(all(a), r) - lower_bound(all(a), l);
}

void Compress()
{
    FOR(i, 1, n) vals.push_back(x[i]), vals.push_back(y[i]);
    sort(all(vals));
    vals.erase(unique(all(vals)), vals.end());

    m = sz(vals);
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    freopen(name".inp", "r", stdin);
    freopen(name".out", "w", stdout);

    cin >> n;
    FOR(i, 1, n) cin >> x[i] >> y[i];

    Init();
    Compress();

    FOR(i, 1, n)
    {
        yPos[GetId(x[i])].push_back(y[i]);
        xPos[GetId(y[i])].push_back(x[i]);
    }

    FOR(i, 1, m) sort(all(xPos[i])), sort(all(yPos[i]));

    int q; cin >> q;
    while (q--)
    {
        int xq, yq;
        cin >> xq >> yq;

        int res = 0;
        FOR(k, 1, 60)
        {
            if (k & 1)
            {
                int yId = GetId(yq - yf[k]);
                if (!yId) continue;

                int l = min(xf[k], xf[k - 1]), r = max(xf[k], xf[k - 1]);
                res += Count(xq - r, xq - l, xPos[yId]);
            }
            else
            {
                int xId = GetId(xq - xf[k]);
                if (!xId) continue;

                int l = min(yf[k], yf[k - 1]), r = max(yf[k], yf[k - 1]);
                res += Count(yq - r, yq - l, yPos[xId]);
            }

            int xId = GetId(xq - xf[k]);
            if (xId) res -= Count(yq - yf[k], yq - yf[k], yPos[xId]);
        }

        cout << res << '\n';
    }

    return 0;
}