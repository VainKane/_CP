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

struct Node
{
    Node() { memset(child, 0, sizeof child); mark[0] = mark[1] = 0; }
    bool mark[2];
    int child[26];
};

struct Trie
{
    vector<Node> t;
    int n, timer = 0;

    Trie(int _n = 0)
    {
        n = _n, timer = 0;
        t.assign(n + 5, Node());
    }

    void Add(string &s, bool p)
    {
        int u = 0;

        for (auto &c : s)
        {
            int k = c - 'a';
            t[u].child[k] = t[u].child[k] ? t[u].child[k] : ++timer;
            
            u = t[u].child[k];
            t[u].mark[p] = true;
        }
    }
};

Trie trie;
bool dp[N], mark[2];

void DFS(int u, bool p = 0)
{
    REP(c, 26)
    {
        int v = trie.t[u].child[c];
        if (!v) continue;

        DFS(v, !p);

        if (!trie.t[v].mark[p]) continue;
        dp[u] |= !trie.t[v].mark[!p] | !dp[v];
    }
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    trie = Trie(2e5);

    REP(j, 2)
    {
        int n; cin >> n;
        while (n--)
        {
            string s; cin >> s;
            trie.Add(s, j);
        }
    }

    DFS(0, 0);
    cout << (dp[0] ? "Nina" : "Emilija");

    return 0;
}