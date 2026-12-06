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
#define name "NOEL"

using ll = long long;
using ii = pair<int, int>;

template <class T> bool maxi(T &x, T const &y) { return x < y ? x = y, 1 : 0; }
template <class T> bool mini(T &x, T const &y) { return x > y ? x = y, 1 : 0; }

int const N = 2e5 + 5;

int n, q;
int a[N];

namespace Sub1
{
    bool CheckSub() { return n <= 12 && q <= 1024; }

    bool mark[13];

    bool Check(vector<int> &v)
    {
        FOR(i, 1, sz(v) - 1)
        {
            bool haha = true;
            FOR(j, v[i - 1] + 1, v[i])
            {
                if (mark[a[j]]) haha = false;
                mark[a[j]] = true;
            }

            FOR(j, v[i - 1] + 1, v[i]) mark[a[j]] = false;
            if (!haha) return false;
        }

        return true;
    }

    void Process()
    {
        while (q--)
        {
            int l, r, x, y;
            cin >> l >> r >> x >> y;
            x--, y--;

            if (l == r)
            {
                cout << "1\n";
                continue;
            }

            vector<vector<int>> st;

            REP(mask, MK(r - l))
            {
                vector<int> v = {l - 1};

                for (int tmp = mask; tmp; tmp ^= tmp & -tmp)
                    v.push_back(__builtin_ctz(tmp) + l);

                v.push_back(r);

                if (Check(v))
                {
                    st.push_back({});
                    FOR(i, 1, sz(v) - 1) st.back().push_back(v[i] - v[i - 1]);
                }
            }

            sort(all(st), [](vector<int> &a, vector<int> &b)
            {
                REP(i, min(sz(a), sz(b))) if (a[i] != b[i]) return a[i] > b[i];
                return sz(a) > sz(b);
            });

            auto Solve = [=]()
            {
                REP(i, min(sz(st[x]), sz(st[y]))) if (st[x][i] != st[y][i]) return i;
                return min(sz(st[x]), sz(st[y]));
            };

            cout << Solve() << '\n';
        }
    }
}

namespace Sub2
{
    bool CheckSub() { return true; }

    int const LOG = 20;

    int pre[N], last[N];
    int up[LOG][N];

    void Process()
    {
        FOR(i, 1, n) pre[i] = last[a[i]], last[a[i]] = i;
        FOR(i, 1, n)
        {
            up[0][i] = up[0][i - 1];
            while (up[0][i] <= n && pre[up[0][i]] < i) up[0][i]++;
        }

        FOR(j, 1, 31 - __builtin_clz(n)) FOR(i, 1, n - MK(j) + 1)
            up[j][i] = up[j - 1][up[j - 1][i]];

        while (q--)
        {
            int l, r, x, y;
            cin >> l >> r >> x >> y;

            int cnt = 0;
            FORD(j, 31 - __builtin_clz(r - l + 1), 0) if (up[j][l] && up[j][l] <= r)
                l = up[j][l], cnt += MK(j);

            cout << cnt + 1 << '\n';
        }
    }
}

namespace Sub4
{
    bool CheckSub() { return n <= 2000 && q <= 20000; }

    int const N = 2009;
    int const NMOD = 2;
    ll const MODS[] = {(ll)1e18 + 3, (ll)1e18 + 19};

    void AddMod(ll &x, ll const &y, ll MOD)
    {
        x += y;
        if (x >= MOD) x -= MOD;
        if (x < 0) x += MOD;
    }

    struct BigNum
    {
        ll x[NMOD];
        ll val;
    
        BigNum() { memset(x, 0, sizeof x); val = 0; }

        BigNum operator + (BigNum const other) const
        {
            BigNum res = *this;

            REP(k, NMOD) AddMod(res.x[k], other.x[k], MODS[k]);
            res.val += other.val;

            if (res.val > MODS[0])
            {
                res.val -= MODS[0];
                REP(k, NMOD) AddMod(res.x[k], 1, MODS[k]);
            }

            return res;
        }

        BigNum operator - (BigNum const other) const
        {
            BigNum res = *this;

            REP(k, NMOD) AddMod(res.x[k], -other.x[k], MODS[k]);
            res.val -= other.val;

            if (res.val < 0)
            {
                res.val += MODS[0];
                REP(k, NMOD) AddMod(res.x[k], -1, MODS[k]);
            }

            return res;
        }
    };

    int pre[N], last[N];
    int nxt[N];

    BigNum f[N][N], suf[N][N];

    void GetSeq(int l, int r, ll k, vector<int> &res)
    {
        res.clear();
        while (l <= r) FORD(i, nxt[l], l + 1)
        {
            if ((f[i][r].x[0] || f[i][r].x[1]) || f[i][r].val >= k)
            {
                res.push_back(i - l);
                l = i;
                break;
            }
            else k -= f[i][r].val;
        }
    }

    void Process()
    {
        FOR(i, 1, n) pre[i] = last[a[i]], last[a[i]] = i;
        FOR(i, 1, n)
        {
            nxt[i] = nxt[i - 1];
            while (nxt[i] <= n && pre[nxt[i]] < i) nxt[i]++;
        }

        FOR(i, 1, n) f[i + 1][i].val = suf[i + 1][i].val = 1;
        FORD(l, n, 1) FOR(r, l, n)
        {
            f[l][r] = suf[l + 1][r] - suf[min(r + 1, nxt[l]) + 1][r];
            suf[l][r] = suf[l + 1][r] + f[l][r];
        }

        vector<int> v1, v2;
        int l, r;
        ll x, y;

        while (q--)
        {
            cin >> l >> r >> x >> y;
            auto Solve = [=](vector<int> a, vector<int> b)
            {
                REP(i, min(sz(a), sz(b))) if (a[i] != b[i]) return i;
                return min(sz(a), sz(b));
            };

            GetSeq(l, r, x, v1), GetSeq(l, r, y, v2);
            cout << Solve(v1, v2) << '\n';
        }
    }
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);
    
    freopen(name".inp", "r", stdin);
    freopen(name".out", "w", stdout);

    cin >> n >> q;
    FOR(i, 1, n) cin >> a[i];

    if (Sub1::CheckSub()) return Sub1::Process(), 0;
    if (Sub4::CheckSub()) return Sub4::Process(), 0;
    if (Sub2::CheckSub()) return Sub2::Process(), 0;

    return 0;
}