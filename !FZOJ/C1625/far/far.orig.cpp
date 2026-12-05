#include <bits/stdc++.h>
constexpr int N = 55;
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
} C[N][N], f[N][N][N][2];
int com2[N];
Mint pw2[N*N];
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
    f[1][1][1][0] = 1;
    for (int i = 1; i < n; i++) {
        for (int j = i; j < n; j++)
            for (int k = 1; k <= j; k++)
                for (int l = j+1; l <= n; l++) {
                    f[i+1][l][l-j][0] += f[i][j][k][0] * (pw2[k] - 1).pow(l-j) * pw2[com2[l-j]] * C[n-1-j][l-j];
                    f[i+1][l][l-j][1] += f[i][j][k][0] * (pw2[k] - 1).pow(l-j) * pw2[com2[l-j]] * C[n-1-j][l-j-1] * i
                                      +  f[i][j][k][1] * (pw2[k] - 1).pow(l-j) * pw2[com2[l-j]] * C[n-j][l-j];
                }
    }
    Mint ans = 0;
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= n; j++)
            ans += f[i][n][j][1];
    printf("%d\n", ans);
}