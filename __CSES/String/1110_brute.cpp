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

int n;
string s;

string BFS()
{
    vector<int> q;

    char mn = 'z' + 1;
    FOR(i, 1, n)
    {
        if (mini(mn, s[i])) q = {i};
        else if (mn == s[i]) q.push_back(i);
    }

    string res = "";
    res += mn;

    REP(haha, n - 1)
    {
        vector<int> nxt;
        mn = 'z' + 1;

        for (auto &i : q)
        {
            if (mini(mn, s[i + 1])) nxt = {i + 1};
            else if (mn == s[i + 1]) nxt.push_back(i + 1);
        }

        res += mn;
        q = nxt;
    }

    return res;
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    cin >> s;

    n = sz(s);
    s += s;
    s = " " + s;

    []()
    {
        FOR(i, 1, n) if (s[i] != s[1]) return;
        FOR(i, 1, n) cout << s[i];
        exit(0);
    }();

    cout << BFS();

    return 0;
}