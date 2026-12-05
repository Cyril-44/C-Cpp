#include <bits/stdc++.h>
constexpr int N = 405;
int Mod;
struct Mint {
    Mint& operator+=(const Mint o) { if ((val += o.val) >= Mod) val -= Mod; return *this; }
    Mint& operator-=(const Mint o) { if ((val -= o.val) < 0) val += Mod; return *this; }
    Mint& operator*=(const Mint o) { val = 1ull * val * o.val % Mod; return *this; }
    friend Mint operator+(Mint x, const Mint y) { return x += y; }
    friend Mint operator-(Mint x, const Mint y) { return x -= y; }
    friend Mint operator*(Mint x, const Mint y) { return x *= y; }
    Mint pow(int n) const {
        Mint res = 1, b = *this;
        for (; n; n >>= 1, b *= b)
            if (n & 1) res *= b;
        return res;
    }
    Mint(int v = 0) : val(v) {}
private: int val;
} C[N][N], f[N][N], g[N][N];
// f: 方案数, g: 和
int com2[N];
Mint pw2[N*N], pww[N][N];
int main() {
    int n;
    scanf("%d%d", &n, &Mod);
    for (int i = 0; i <= n; i++) {
        C[i][0] = C[i][i] = 1;
        for (int j = 1; j < i; j++)
            C[i][j] = C[i-1][j-1] + C[i-1][j];
    }
    pw2[0] = 1;
    for (int i = 1; i <= n*n; i++) pw2[i] = pw2[i-1] + pw2[i-1];
    for (int i = 1; i <= n; i++) com2[i] = i * (i-1) / 2;
    for (int i = 1; i <= n; i++) {
        pww[i][0] = 1;
        const Mint base = (pw2[i] - 1);
        for (int j = 1; j <= n; j++)
            pww[i][j] = pww[i][j-1] * base;
    }
    f[1][1] = 1;
    for (int i = 1; i < n; i++)
        for (int j = 1; j <= n; j++)
            for (int k = 1; i+k <= n; k++) {
                const Mint coef = C[n-i][k] * pww[j][k] * pw2[com2[k]];
                f[i+k][k] += f[i][j] * coef;
                g[i+k][k] += (g[i][j] + f[i][j] * (n - i)) * coef; // 经典拆贡献：将层数 t 贡献分拆到每一层中去计算，变成 \sum_{i=1}^n [i \ge t]
            }
    Mint ans = 0;
    for (int j = 1; j <= n; j++) ans += g[n][j];
    printf("%d\n", ans * Mint(n-1).pow(Mod-2));
}