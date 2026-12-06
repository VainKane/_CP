#include <bits/stdc++.h>
#ifndef LOCALONLY
#include "radiolib.h"
#endif // LOCALONLY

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

int const N = 1e4 + 5;

int n, m;
vector<int> adj[N];
int deg[N];

vector<int> topo;
int c[N], w[N];

vector<int> nodes;
bool visited[N];

ll sum[6];

void BFS()
{
    queue<int> q;
    FOR(u, 1, n) if (deg[u] <= 5) q.push(u);

    while (!q.empty())
    {
        int u = q.front(); q.pop();
        topo.push_back(u);
        for (auto &v : adj[u]) if (--deg[v] == 5) q.push(v);
    }
}

void DFS(int u, int c1, int c2)
{
    visited[u] = true;
    nodes.push_back(u);
    for (auto &v : adj[u]) if (!visited[v] && (c[v] == c1 || c[v] == c2)) DFS(v, c1, c2);
}

namespace personA
{
    string Alice(int _n, int _m, vector<ii> const &_edges)
    {
        n = _n, m = _m;
        for (auto &e : _edges)
        {
            adj[e.F].push_back(e.S);
            adj[e.S].push_back(e.F);
            deg[e.F]++, deg[e.S]++;
        }

        BFS();
        reverse(all(topo));

        for (auto &u : topo)
        {
            int mask = MK(5) - 1;

            vector<int> tmp;
            for (auto &v : adj[u]) if (c[v])
            {
                tmp.push_back(v);
                if (BIT(c[v] - 1, mask)) mask ^= MK(c[v] - 1);
            }

            if (!mask) REP(i, 4) FOR(j, i + 1, 4)
            {
                for (auto &z : nodes) visited[z] = false;
                nodes.clear();
                DFS(tmp[i], c[tmp[i]], c[tmp[j]]);

                if (visited[tmp[j]]) continue;

                int haha = c[tmp[i]] ^ c[tmp[j]];
                for (auto &z : nodes) c[z] ^= haha;

                mask = MK(5) - 1;
                for (auto &z : tmp) if (BIT(c[z] - 1, mask)) mask ^= MK(c[z] - 1);
                break;
            }

            c[u] = __builtin_ctz(mask) + 1;
        }

        string res = "";
        FOR(u, 1, n) res += c[u] + '0';
        return res;
    }
}

namespace personB
{
    vector<int> Bob(int _n, vector<int> const &_w, string const &_s)
    {
        n = _n;
        FOR(i, 1, n) w[i] = _w[i - 1], c[i] = _s[i - 1] - '0';

        memset(sum, 0, sizeof sum);

        FOR(u, 1, n) sum[c[u]] += w[u];
        int cl = max_element(sum + 1, sum + 6) - sum;

        vector<int> res;
        FOR(u, 1, n) if (c[u] == cl) res.push_back(u);
        return res;
    }
}

#ifdef LOCALONLY
int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    int n, m;
    vector<int> w;
    vector<ii> edges;

    cin >> n >> m;
    REP(haha, n)
    {
        int x; cin >> x;
        w.push_back(x);
    }

    REP(haha, m)
    {
        int u, v;
        cin >> u >> v;
        edges.push_back({u, v});
    }

    string c = personA::Alice(n, m, edges);
    vector<int> res = personB::Bob(n, w, c);
    // for (auto &x : res) cout << x << ' ';

    return 0;
}
#endif // LOCALONLY