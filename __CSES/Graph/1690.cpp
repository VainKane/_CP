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
int const MOD = 1e9 + 7;

void Add(int &x, int const &y)
{
    x += y;
    if (x >= MOD) x -= MOD;
}

int n, m;
int adj[N][N];

int Cycle()
{
    vector<int> cy;
    REP(i, n) cy.push_back(i);
    cy.push_back(0);

    auto Check = [&cy]()
    {
        if (n == 2) return adj[0][1];

        int res = 1;
        REP(i, n) res = 1LL * res * adj[cy[i]][cy[i + 1]] % MOD;
        return res;
    };

    int res = 0;
    do
    {
        // Add(res, Check());
        if (Check())
        {
            cout << '\n';
            for (auto &x : cy) cout << x << ' ';
            cout << ": " << Check() << '\n';
        }
    } while (next_permutation(cy.begin() + 1, cy.end() - 1));

    return res;
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    cin >> n >> m;
    FOR(i, 1, m)
    {
        int u, v;
        cin >> u >> v;

        u--, v--;
        adj[u][v]++, adj[v][u]++;
    }

    cout << Cycle();

    return 0;
}