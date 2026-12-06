#include <bits/stdc++.h>
using namespace std;

#define TASKNAME "TASKNAME"
#define sp ' '
#define endl '\n'
#define all(x) x.begin(), x.end()
#define FOR(i, a, b) for (int i = (a), _b = (b); i <= _b; ++i)
#define FORD(i, a, b) for (int i = (a), _b = (b); i >= _b; --i)

template<class T> bool mini(T &a, const T &b) { return a > b ? a = b, 1 : 0; }
template<class T> bool maxi(T &a, const T &b) { return a < b ? a = b, 1 : 0; }

using ll = long long;
using pii = pair<int, int>;

const int N = 5e4 + 5;
int n, q;
int a[N];
vector<int> adj[N];
struct Query {
    int t, u, v;
} qr[N];

const int B = 220;

struct Query12 {
    int l, r, id;
    
    bool operator<(const Query12 &o) const {
        const int b1 = l / B;
        const int b2 = o.l / B;
        if (b1 != b2) return b1 < b2;
        return b1 & 1 ? r > o.r : r < o.r;
    }
};

vector<Query12> qr1, qr2;

struct Query3 {
    int l, r, p, id;
};

vector<Query3> qr3;

void enter() {
    cin >> n >> q;
    FOR(i, 1, n) cin >> a[i];
    for (int i = 1, u, v; i < n; ++i) {
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    FOR(i, 1, q) {
        auto &[t, u, v] = qr[i];
        cin >> t >> u;
        if (t == 3) cin >> v;
    }
}

int tour[N];
int in[N], out[N];
int timer;

void dfs(int u, int pre) {
    tour[in[u] = ++timer] = u;
    for (const int &v: adj[u]) if (v != pre) dfs(v, u);
    out[u] = timer;
}

int main() {
    cin.tie(0)->sync_with_stdio(0);
    // if (fopen(TASKNAME".inp", "r")) {
    //     freopen(TASKNAME".inp", "r", stdin);
    //     freopen(TASKNAME".out", "w", stdout);
    // }

    freopen("C.inp", "r", stdin);
    enter();

    dfs(1, 0);

    const int N = 2005;

    static int g[N];
    FOR(i, 1, n) g[a[i]]++;

    FOR(i, 1, q) {
        const auto &[t, u, v] = qr[i];

        static int f[N];
        
        int res = -1;

        if (t == 1) {
            memset(f, 0, sizeof f);
            FOR(i, in[u], out[u]) if (++f[a[tour[i]]] * 2 > (out[u] - in[u] + 1)) res = a[tour[i]];
        }

        if (t == 2) {
            memcpy(f, g, sizeof f);
            FOR(i, in[u], out[u]) --f[a[tour[i]]];
            FOR(i, 1, n) if (f[i] * 2 > (n - out[u] + in[u] - 1)) res = i;
        }

        if (t == 3) {
            memset(f, 0, sizeof f);
            
            auto findPath = [&N](int source, int sink) -> vector<int> {
                static int trace[N];
                memset(trace, 0, sizeof trace);

                static queue<int> q;
                q = queue<int>();

                trace[source] = -1;
                q.push(source);

                while (q.size()) {
                    int u = q.front();
                    q.pop();

                    if (u == sink) {
                        vector<int> res;
                        while (u != -1) res.push_back(u), u = trace[u];
                        return res;
                    }

                    for (const int &v: adj[u]) if (not trace[v]) trace[v] = u, q.push(v);
                }

                return {};
            };

            vector<int> path = findPath(u, v);
            for (const int &u: path) if (++f[a[u]] * 2 > path.size()) res = a[u];
        }

        printf("%d\n", res);
    }

    return 0;
}