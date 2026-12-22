// #pragma GCC optimize("O3,Ofast,unroll-loops")
// #pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")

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
#define name "t34"

using ll = long long;
using ii = pair<int, int>;

template <class T> bool maxi(T &x, T const &y) { return x < y ? x = y, 1 : 0; }
template <class T> bool mini(T &x, T const &y) { return x > y ? x = y, 1 : 0; }

mt19937_64 rd(time(0));
ll Rand(ll l, ll r) { return l + (ll)rd() * rd() % (r - l + 1); }

int const N = 1e5 + 5;
int const lim = 30 * 1000;

int n, c;
int t[N], v[N], k[N];

vector<int> adj[N], revAdj[N];
bool visited[N];

bool mark[N], resMark[N];
ll val, resVal;
ll cost;

int id[N];

vector<int> GetNodes(int s, vector<int> adj[], bool mark[], bool st)
{
    vector<int> nodes;

    queue<int> q;
    q.push(s);
    visited[s] = true;

    while (!q.empty())
    {
        int u = q.front(); q.pop();
        nodes.push_back(u);

        for (auto &v : adj[u]) if (mark[v] == st && !visited[v])
        {
            visited[v] = true;
            q.push(v);
        }
    }

    for (auto &u : nodes) visited[u] = false;
    return nodes;
}

pair<ll, ll> Eval()
{
    pair<ll, ll> res = {0, 0};
    FOR(u, 1, n) if (!mark[u]) res.F += t[u], res.S += v[u];
    return res;
}

void SetRes() { FOR(i, 1, n) resMark[i] = mark[i]; }

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    freopen(name".inp", "r", stdin);
    freopen(name".out", "w", stdout);

    cin >> n >> n >> c;
    FOR(i, 1, n)
    {
        cin >> t[i] >> v[i] >> k[i];
        adj[i].assign(k[i], 0);
        REP(j, k[i])
        {
            cin >> adj[i][j];
            adj[i][j]++;
            revAdj[adj[i][j]].push_back(i);
        }
    }

    FOR(i, 1, n) id[i] = i;

    auto startTime = chrono::steady_clock::now();
    while (chrono::duration_cast<chrono::milliseconds>(chrono::steady_clock::now() - startTime).count() <= lim)
    {
        cerr << resVal << '\n';
        bool opt = false;

        shuffle(id + 1, id + n + 1, rd);
        // cost = 0;
        FOR(i, 1, n) FOR(j, i + 1, n)
        {
            swap(mark[i], mark[j]);
            auto nxt = Eval();
            if (nxt.F <= c && maxi(val, nxt.S))
            {
                opt = true;
                break;
            }
            swap(mark[i], mark[j]);
        }

        FOR(i, 1, n) if (!mark[id[i]])
        {
            vector<int> nodes = GetNodes(id[i], adj, mark, false);

            ll sumT = 0, sumV = 0;
            for (auto &u : nodes) sumT += t[u], sumV += v[u];

            if (cost + sumT > c) continue;

            for (auto &u : nodes) mark[u] = true;
            cost += sumT, val += sumV;
            opt = true;
        }


        if (maxi(resVal, val)) SetRes();
        if (!opt)
        {
            REP(haha, max(10, n / 2)) mark[Rand(1, n)] = false;
            
            cost = val = 0;
            FOR(u, 1, n) if (mark[u]) cost += t[u], val += v[u];
        }
    }

    cerr << resVal << ' ' << cost;
    
    int cnt = 0;
    FOR(i, 1, n) cnt += resMark[i];

    cout << cnt << '\n';
    FOR(i, 1, n) if (resMark[i]) cout << i << ' ';

    return 0;
}