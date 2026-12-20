#include <bits/stdc++.h>
using namespace std;

#define TASK "TTTNTV"
#define FOR(i, a, b) for (int i = (a), ___b = (b); i <= ___b; ++i)
#define FORD(i, a, b) for (int i = (a), ___b = (b); i >= ___b; --i)
#define all(x) x.begin(), x.end()

template<class T> bool mini(T &a, const T &b) { return a > b ? a = b, 1 : 0; }
template<class T> bool maxi(T &a, const T &b) { return a < b ? a = b, 1 : 0; }

using ll = long long;
using pii = pair<int, int>;

const int N = 5005;
int n;
int a[N];

void enter() {
    cin >> n;
    FOR(i, 1, n) cin >> a[i];
}

int f[N][N][2];

void brute() {
    FOR(i, 1, n) FOR(j, i + 1, n) f[i][j][1] = 0x3f3f3f3f;
    FOR(i, 1, n) f[i][i][0] = f[i][i][1] = a[i];

    FORD(l, n, 1) FOR(r, l + 1, n)
    {
        int len = (r - l + 2) / 2;
        FOR(k, l + len - 1, r - 1)
        {
            maxi(f[l][r][0], f[l][k][1]);
            mini(f[l][r][1], f[l][k][0]);
        }

        FOR(k, l + 1, r - len + 1)
        {
            maxi(f[l][r][0], f[k][r][1]);
            mini(f[l][r][1], f[k][r][0]);
        }
    }

    cout << f[1][n][0] << '\n';
}

bool solveAscending() {
    FOR(i, 1, n - 1) if (a[i] > a[i + 1]) return 0;

    int L = 1, R = n;
    bool turn = 0;

    while (L < R) {
        int MIN_LEN = (R - L) / 2 + 1;
        if (turn == 0) L = R - MIN_LEN + 1;
        else R = L + MIN_LEN - 1;
        turn ^= 1;
    }

    cout << a[L] << '\n';

    return 1;
}

int main() {
    cin.tie(0)->sync_with_stdio(0);
    if (fopen(TASK".inp", "r")) {
        freopen(TASK".inp", "r", stdin);
        freopen(TASK".ans", "w", stdout);
    }

    enter();

    if (solveAscending());
    else brute();

    return 0;
}