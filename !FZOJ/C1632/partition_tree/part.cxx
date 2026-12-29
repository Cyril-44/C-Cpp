#include <bits/stdc++.h>
using namespace std;
constexpr int N = 30005, MOD = 998244353;
int n, m, dep[N], mnl[N], f[N][305];
vector<int> g[N];
struct N1 {
    int fa, mn, mx;
} fa[N][20];
struct N2 {
    int l, r;
} a[N][20];
void dfs(int x, int fth) {
    fa[x][0].fa = fth;
    dep[x] = dep[fth] + 1;
    fa[x][0].mn = fa[x][0].mx = x;
    for (int i = 1; i <= 18; i++) {
        fa[x][i].fa = fa[fa[x][i - 1].fa][i - 1].fa;
        fa[x][i].mn = min(fa[x][i - 1].mn, fa[fa[x][i - 1].fa][i - 1].mn);
        fa[x][i].mx = max(fa[x][i - 1].mx, fa[fa[x][i - 1].fa][i - 1].mx);
    }
    for (int y : g[x]) {
        if (y != fth) dfs(y, x);
    }
}
N2 inq(int l, int r) {
    int k = __lg(r - l + 1);
    return {min(a[l][k].l, a[r - (1 << k) + 1][k].l), max(a[l][k].r, a[r - (1 << k) + 1][k].r)};
}
int work(int l, int L, int R) {
    if (l == L) return l;
    N2 x = inq(L, R - 1);
    return work(L, x.l, R);
}
N2 calc(int x, int y) {
    if (dep[x] < dep[y]) swap(x, y);
    int mn = min(x, y), mx = max(x, y);
    for (int i = 18; i >= 0; i--) {
        if (dep[fa[x][i].fa] >= dep[y]) {
            mn = min(mn, fa[x][i].mn);
            mx = max(mx, fa[x][i].mx);
            x = fa[x][i].fa;
        }
    }
    if (x == y) return {mn, mx};
    for (int i = 18; i >= 0; i--) {
        if (fa[x][i].fa != fa[y][i].fa) {
            mn = min({mn, fa[x][i].mn, fa[y][i].mn});
            mx = max({mx, fa[x][i].mx, fa[y][i].mx});
            x = fa[x][i].fa, y = fa[y][i].fa;
        }
    }
    mn = min({mn, fa[x][0].mn, fa[y][0].mn, fa[x][0].fa});
    mx = max({mx, fa[x][0].mx, fa[y][0].mx, fa[x][0].fa});
    return {mn, mx};
}
int main() {
    cin >> n >> m;
    m++;
    for (int i = 1; i < n; i++) {
        int x, y;
        scanf("%d%d", &x, &y);
        g[x].push_back(y);
        g[y].push_back(x);
    }
    dfs(1, 0);
    for (int i = 1; i < n; i++) { a[i][0] = calc(i, i + 1); }
    for (int j = 1; j <= 18; j++) {
        for (int i = 1; i < n; i++) {
            if (i + (1 << j - 1) >= n)
                a[i][j] = a[i][j - 1];
            else {
                a[i][j].l = min(a[i][j - 1].l, a[i + (1 << j - 1)][j - 1].l);
                a[i][j].r = max(a[i][j - 1].r, a[i + (1 << j - 1)][j - 1].r);
            }
        }
    }
    for (int i = 1; i < n; i++) {
        mnl[i + 1] = work(i, a[i][0].l, a[i][0].r);
    }
    f[0][0] = 1;
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m && j <= i; j++) {
            f[i][j] = f[i - 1][j - 1];
            for (int k = mnl[i] - 1; k >= 0; k = mnl[k] - 1) {
                if (i == n) cout << i << " " << j << " " << k << endl;
                if (inq(k + 1, i - 1).r > i) break;
                f[i][j] = (f[i][j] + f[k][j - 1]) % MOD;
                if (!k) break;
            }
        }
    }
    for (int i = 1; i <= m; i++) { printf("%d\n", f[n][i]); }
    return 0;
}