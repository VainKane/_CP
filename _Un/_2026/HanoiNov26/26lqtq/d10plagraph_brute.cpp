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

int const N = 20;

int n, m;
int adj[N];

int cy[N + 1], pos[N];
int c[N][N];

vector<ii> e;

vector<int> Cycle()
{
    vector<int> cy;
    REP(i, n) cy.push_back(i);
    cy.push_back(0);

    auto Check = [&cy]()
    {
        REP(i, n) if (!BIT(cy[(i + 1) % n], adj[cy[i]])) return false;
        return true;
    };

    do
    {
        if (Check()) return cy;
    } while (next_permutation(cy.begin() + 1, cy.end() - 1));

    return {};
}

bool Check()
{
    REP(i, n) for (int tmp = adj[cy[i]]; tmp; tmp ^= tmp & -tmp)
    {
        int j = pos[__builtin_ctz(tmp)];
        if (j < i) continue;

        FOR(x, i + 1, j - 1) for (int tmp = adj[cy[x]]; tmp; tmp ^= tmp & -tmp)
        {
            int y = pos[__builtin_ctz(tmp)];
            if (y < x || c[i][j] != c[x][y] || j > i) continue;
            if (j < y) return false;
        }
    }

    return true;
}

bool Solve()
{
    REP(mask, MK(sz(e)))
    {
        REP(i, sz(e)) c[e[i].F][e[i].S] = 1 + BIT(i, mask);
        if (Check()) return true;
    }

    return false;
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    int t; cin >> t;
    while (t--)
    {
        cin >> n >> m;

        memset(adj, 0, sizeof adj);
        FOR(i, 1, m)
        {
            int u, v;
            cin >> u >> v;

            u--, v--;
            adj[u] |= MK(v), adj[v] |= MK(u);
        }

        if (n >= 3 && m > 3 * n - 6)
        {
            cout << "NO\n";
            continue;
        }

        vector<int> tmp = Cycle();
        FOR(i, 0, n) cy[i] = tmp[i];

        FOR(i, 1, n)
        {
            adj[cy[i]] ^= MK(cy[i - 1]);
            adj[cy[i - 1]] ^= MK(cy[i]);
        }

        REP(i, n) pos[cy[i]] = i;

        e.clear();
        REP(i, n) for (int tmp = adj[cy[i]]; tmp; tmp ^= tmp & -tmp)
        {
            int j = pos[__builtin_ctz(tmp)];
            if (j > i) e.push_back({i, j});
        }

        cout << (Solve() ? "YES\n" : "NO\n");
    }

    return 0;
}