#include <bits/stdc++.h>
constexpr int N = 100005, M = 200005, K = 205, MOD = 998244353;
#ifdef CLANGD
# define N 15
#endif
std::vector<int> g[N];
struct Mint {
    Mint& operator+=(const Mint o) { if ((val += o.val) >= MOD) val -= MOD; return *this; }
    Mint& operator-=(const Mint o) { if ((val -= o.val) < 0) val += MOD; return *this; }
    Mint& operator*=(const Mint o) { val = 1ull * val * o.val % MOD; return *this; }
    friend Mint operator+(Mint x, const Mint y) { return x += y; } 
    friend Mint operator-(Mint x, const Mint y) { return x -= y; } 
    friend Mint operator*(Mint x, const Mint y) { return x *= y; } 
    Mint pow(int n) const {
        Mint res = 1, b = *this;
        for (; n; n >>= 1, b *= b) if (n & 1) res *= b;
        return res;
    }
    Mint(int v=0) : val(v) {}
    template<typename T> explicit operator T() const { return static_cast<T>(val); }
private: int val;
} f[N][K]; // 表示选了一条 i 到 n 的路径，又选了一条
Mint fac[M], ifac[M];
Mint com(int n, int m) { return fac[n] * ifac[m] * ifac[n-m]; }
int main() {
    int n, m, k;
    scanf("%d%d%d", &n, &m, &k);
    for (int i = 0, u, v; i < m; i++) {
        scanf("%d%d", &u, &v);
        g[u].push_back(v);
    }
    fac[0] = 1;
    for (int i = 1; i <= m; i++) fac[i] = fac[i-1] * i;
    ifac[m] = fac[m].pow(MOD-2);
    for (int i = m; i >= 1; i--) ifac[i-1] = ifac[i] * i;
    for (int i = 0; i <= k; i++) f[1][i] = com(m, i);
    for (int u = 1; u <= n; u++) {
        for (int v : g[u]) {
            f[v][0] += f[u][0];
            Mint pre = f[u][0];
            for (int i = 1; i <= k; i++) {
                f[v][i] += f[u][i] - pre;
                pre = f[u][i] - pre;
            }
        }
        // for (int i = 0; i <= k; i++)
        //     fprintf(stderr, "%d%c", f[u][i], " \n"[i==k]);
    }
    for (int i = 0; i <= k; i++)
        printf("%d ", f[n][i] * (com(m, i) * f[n][0]).pow(MOD-2));
    putchar('\n');
}