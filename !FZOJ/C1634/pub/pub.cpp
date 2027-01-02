#include <bits/stdc++.h>
constexpr int N = 305;
int Mod;
struct Mint {
    Mint& operator+=(const Mint o) { if ((val += o.val) >= Mod) val -= Mod; return *this; }
    Mint& operator-=(const Mint o) { if ((val -= o.val) < 0) val += Mod; return *this; }
    Mint& operator*=(const Mint o) { val = 1ull * val * o.val % Mod; return *this; }
    friend Mint operator+(Mint x, const Mint y) { return x += y; }
    friend Mint operator-(Mint x, const Mint y) { return x -= y; }
    friend Mint operator*(Mint x, const Mint y) { return x *= y; }
    Mint pow(int n) const {
        Mint res = 1, base = *this;
        for (; n; n >>= 1, base *= base)
            if (n & 1) res *= base;
        return res;
    }
    Mint(int v=0) : val(v) {}
private: int val;
} f[N][N], ans[N], pw2[N*N]; // f[i][j] 表示前 i 个数自由分 j 段，每一段贡献是 2^{len-1}
int main() {
    int n;
    scanf("%d%d", &n, &Mod);
    const int tot = n * (n+1) / 2;
    pw2[0] = 1;
    for (int i = 1; i <= tot; i++) pw2[i] = pw2[i-1] + pw2[i-1];
    f[0][0] = 1;
    for (int i = 0; i < n; i++)
        for (int j = 0; j <= i; j++)
            for (int k = 1; k <= n-i; k++)
                f[i+k][j+1] += f[i][j] * pw2[(k-2) * (k-1) / 2];
    for (int i = 1; i <= n; i++) {
        ans[i] = pw2[i * (i+1) / 2];
        for (int j = 1; j < i; j++)
            ans[i] -= ans[j] * f[i][j];
    }
    printf("%d\n", ans[n]);
}