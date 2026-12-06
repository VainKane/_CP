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

struct Node
{
    int child[26];
    Node() { memset(child, 0, sizeof child); }
};

struct Trie
{
    vector<Node> t;
    int n, timer;

    Trie(int _n = 0)
    {
        n = _n, timer = 0;
        t.assign(n + 5, Node());
    }

    void Add(string &s)
    {
        int u = 0;
        for (auto &c : s)
        {
            int k = c - 'a';
            t[u].child[k] = t[u].child[k] ? t[u].child[k] : ++timer;
            u = t[u].child[k];
        }
    }
};

Trie trie(1e6);

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    int n; cin >> n;
    while (n--)
    {
        string s; cin >> s;
        trie.Add(s);
    }

    cout << trie.timer + 1;

    return 0;
}