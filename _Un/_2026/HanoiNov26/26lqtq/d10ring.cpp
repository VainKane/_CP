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

int const N = 2009;
const double EPS = 1e-6;

struct Point 
{
    double x, y;

    bool operator < (const Point& o) const
    {
        if (abs(x - o.x) > EPS) return x < o.x;
        return y < o.y - EPS;
    }
    
    bool operator == (const Point& o) const { return abs(x - o.x) <= EPS && abs(y - o.y) <= EPS; }
};

struct Circle
{
    double x, y, r;
    void Input() { cin >> x >> y >> r; }
};

vector<Point> getIntersections(const Circle& c1, const Circle& c2)
{
    double d = hypot(c1.x - c2.x, c1.y - c2.y);
    if (d > c1.r + c2.r + EPS || d < abs(c1.r - c2.r) - EPS || d < EPS) return {};
    double a = (c1.r * c1.r - c2.r * c2.r + d * d) / (2 * d);
    double h = sqrt(max((double)0, c1.r * c1.r - a * a));
    double cx = c1.x + a * (c2.x - c1.x) / d;
    double cy = c1.y + a * (c2.y - c1.y) / d;
    Point p1 = {cx + h * (c1.y - c2.y) / d, cy + h * (c2.x - c1.x) / d};
    Point p2 = {cx - h * (c1.y - c2.y) / d, cy - h * (c2.x - c1.x) / d};
    if (abs(h) < EPS) return {p1};
    return {p1, p2};
}

int n, m;

Circle a[N];
vector<int> adj[N];

vector<Point> v;
bool visited[N];

vector<Point> vc[N];

void DFS(int u)
{
    visited[u] = true;
    for (auto &v : adj[u]) if (!visited[v]) DFS(v);
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    cin >> n;
    FOR(i, 1, n) a[i].Input();

    FOR(i, 1, n) FOR(j, i + 1, n)
    {
        vector<Point> pt = getIntersections(a[i], a[j]);
        if (sz(pt))
        {
            v.push_back(pt[0]);
            vc[i].push_back(pt[0]);
            vc[j].push_back(pt[0]);

            adj[i].push_back(j);
            adj[j].push_back(i);

            if (sz(pt) > 1)
            {
                v.push_back(pt[1]);
                vc[i].push_back(pt[1]);
                vc[j].push_back(pt[1]);
            }
        }
    }

    sort(all(v));
    v.erase(unique(all(v)), v.end());

    FOR(i, 1, n)
    {
        sort(all(vc[i]));
        vc[i].erase(unique(all(vc[i])), vc[i].end());
        m += sz(vc[i]);
    }

    int cc = 0;
    FOR(u, 1, n) if (!visited[u]) DFS(u), cc++;
    cout << m - sz(v) + cc + 1;

    return 0;
}