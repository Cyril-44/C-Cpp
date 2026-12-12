#include <bits/stdc++.h>
constexpr int N = 2005, MOD = 998244353;
struct Mint {
    Mint& operator+=(const Mint o) { if ((val += o.val) >= MOD) val -= MOD; return *this; }
    Mint& operator-=(const Mint o) { if ((val -= o.val) < 0) val += MOD; return *this; }
    Mint& operator*=(const Mint o) { val = 1ull * val * o.val % MOD; return *this; }
    friend Mint operator+(Mint x, const Mint y) { return x += y; }
    friend Mint operator-(Mint x, const Mint y) { return x -= y; }
    friend Mint operator*(Mint x, const Mint y) { return x *= y; }
    Mint (int v = 0) : val(v) {}
    Mint pow(int n) const {
        Mint res = 1, b = *this;
        for (; n; n >>= 1, b *= b) if (n & 1) res *= b;
        return res;
    }
private: int val;
} f[N][N], g[N][N];
int a[N], b[N];
Mint pa[N];
int main() {
    int n, m;
    scanf("%d%d", &n, &m);
    for (int i = 0; i <= n; i++) scanf("%d", &a[i]);
    pa[0] = a[0]; for (int i = 1; i <= n; i++) pa[i] = pa[i-1] + a[i];
    Mint tot = pa[n];
    for (int i = 1; i <= m; i++) scanf("%d", &b[i]), tot = tot.pow(b[i]);
    tot = tot.pow(MOD - 2);
    memcpy(g[0], pa, sizeof pa);
    for (int i = 1; i <= m; i++)
        for (int j = i; j <= n; j++)
            g[i][j] = g[i-1][j].pow(b[i]) - g[i-1][i-1].pow(b[i]);
    f[m][n] = 1;
    for (int i = m; i >= 1; i--)
        for (int j = n; j >= i; j--) {
            f[i-1][j] += f[i][j] * b[i] * g[i-1][j].pow(b[i] - 1);
            f[i-1][i-1] -= f[i][j] * b[i] * g[i-1][i-1].pow(b[i] - 1);
        }
    for (int v = 0; v <= n; v++) {
        Mint ans = 0;
        for (int i = v; i <= n; i++) ans += f[0][i] * a[v];
        printf("%d\n", ans * tot);
    }
    /* for (int v = 0; v <= n; v++) {
        for (int j = 0; j <= n; j++) f[0][j] = j >= v ? a[v] : 0;
        for (int i = 1; i <= m; i++)
            for (int j = i; j <= n; j++)
                f[i][j] = b[i] * (f[i-1][j] * g[i-1][j].pow(b[i] - 1) - f[i-1][i-1] * g[i-1][i-1].pow(b[i] - 1));
        printf("%d\n", f[m][n] * tot);
    } */
}