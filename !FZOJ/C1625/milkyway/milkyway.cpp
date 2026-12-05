#include <bits/stdc++.h>
constexpr int N = 2005, MOD = 998244353;
struct Mint {
    Mint& operator+=(const Mint o) { if ((val += o.val) >= MOD) val -= MOD; return *this; }
    Mint& operator-=(const Mint o) { if ((val -= o.val) < 0) val += MOD; return *this; }
    friend Mint operator+(Mint x, const Mint y) { return x += y; }
    friend Mint operator-(Mint x, const Mint y) { return x -= y; }
    Mint& operator*=(const Mint o) { val = 1ull * val * o.val % MOD; return *this; }
    friend Mint operator*(Mint x, const Mint y) { return x *= y; }
    Mint pow(int n) const {
        Mint res = 1, b = *this;
        for (; n; n >>= 1, b *= b)
            if (n & 1) res *= b;
        return res;
    }
    Mint(int v = 0) : val(v) {}
private: int val;
} f[N][N], tf[N];
std::vector<int> g[N];
int lmt; bool flg;
void dfs(int u, int fa) {
    std::fill(f[u], f[u] + lmt + 1, 1);
    for (int v : g[u]) if (v != fa) {
        dfs(v, u);
        if (!fa) continue;
        memset(tf, 0, sizeof(Mint) * (lmt+1));
        int hi = lmt - (flg && v > u);
        for (int j = 0; j <= hi; j++)
            for (int i = 0; i+j <= lmt; i++)
                tf[i+j] += f[u][i] * f[v][j];
        memcpy(f[u], tf, sizeof(Mint) * (lmt+1));
    }
}
int main() {
    int n, m;
    scanf("%d%d", &n, &m);
    for (int i = 1, u, v; i < n; i++) {
        scanf("%d%d", &u, &v);
        g[u].push_back(v);
        g[v].push_back(u);
    }
    lmt = m / 2; flg = m % 2 == 0;
    Mint ans;
    for (int u = 1; u <= n; u++) {
        dfs(u, 0);
        std::fill(f[u], f[u] + m + 1, 1);
        for (int v : g[u]) {
            int hi = lmt - (flg && v > u);
            memset(tf, 0, sizeof(int) * (m+1));
            for (int j = 0; j <= hi; j++)
                for (int i = 0; i <= m; i++)
                    tf[i+j] += f[u][i] * f[v][j];
            memcpy(f[u], tf, sizeof(int) * (m+1));
        }
        ans += u * f[u][m];
    }
    printf("%d\n", ans);
}