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

int const N = 1e5 + 5;
int const oo = 1e9 + 9;

string rna = "ACGU";
int idx[256];

struct Node
{
    int child[4];
    int mx, mn;
    vector<int> v;

    Node()
    {
        memset(child, 0, sizeof child); v.clear();
        mx = 0, mn = oo;
    }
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

    void Add(string &s, int id)
    {
        int u = 0;

        for (auto &c : s)
        {
            int k = idx[c];
            if (!t[u].child[k]) t[u].child[k] = ++timer;
            
            u = t[u].child[k];

            maxi(t[u].mx, id); mini(t[u].mn, id);
            t[u].v.push_back(id);
        }
    }

    int Get(string &s)
    {
        int u = 0;

        for (auto &c : s)
        {
            int k = idx[c];
            if (!t[u].child[k]) return 0;
            u = t[u].child[k];
        }

        return u;
    }
};

int n, q;
string s[N];

Trie trie, rTrie;

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    REP(i, 4) idx[rna[i]] = i;

    cin >> n >> q;
    FOR(i, 1, n) cin >> s[i];

    trie = rTrie = Trie(2e6);

    sort(s + 1, s + n + 1);
    FOR(i, 1, n)
    {
        trie.Add(s[i], i);
        reverse(all(s[i]));
        rTrie.Add(s[i], i);
    }

    while (q--)
    {
        string pre, suf;
        cin >> pre >> suf;

        reverse(all(suf));

        int idx = trie.Get(pre);
        int l = trie.t[idx].mn, r = trie.t[idx].mx;

        if (l > r || idx == 0)
        {
            cout << "0\n";
            continue;
        }

        idx = rTrie.Get(suf);
        cout << upper_bound(all(rTrie.t[idx].v), r) - lower_bound(all(rTrie.t[idx].v), l) << '\n';
    }

    return 0;
}