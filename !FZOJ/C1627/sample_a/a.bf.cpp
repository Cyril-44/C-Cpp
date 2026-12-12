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
};
struct Mat {
    Mint a[2][2];
    friend Mat operator*(const Mat x, const Mat y) {
        Mat r{};
        for (int i = 0; i < 2; i++) for (int j = 0; j < 2; j++) for (int k = 0; k < 2; k++)
            r.a[i][k] += x.a[i][j] * y.a[j][k];
        return r;
    }
    Mat& operator*=(const Mat o) { return *this = *this * o; }
    Mat& operator+=(const Mat o) {
        for (int i = 0; i < 2; i++)
            for (int j = 0; j < 2; j++)
                a[i][j] += o.a[i][j];
        return *this;
    }
    Mat& operator-=(const Mat o) {
        for (int i = 0; i < 2; i++)
            for (int j = 0; j < 2; j++)
                a[i][j] -= o.a[i][j];
        return *this;
    }
    friend Mat operator+(Mat x, const Mat y) { return x += y; }
    friend Mat operator-(Mat x, const Mat y) { return x -= y; }
    Mat pow(int n) const {
        Mat r{{{1,0},{0,1}}}, b = *this;
        for (; n; n >>= 1, b *= b) if (n & 1) r *= b;
        return r;
    }
} f[2][N];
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
    for (int v = 0; v <= n; v++) {
        for (int j = 0; j <= n; j++) {
            Mint all = pa[j], sel = j >= v ? a[v] : 0;
            f[0][j] = {{{all, sel}, {0, all}}};
        }
        auto fnow = f[0], fnxt = f[1];
        for (int i = 1; i <= m; i++) {
            memset(fnxt, 0, sizeof(f) / 2);
            for (int j = i; j <= n; j++) {
                fnxt[j] = fnow[j].pow(b[i]) - fnow[i-1].pow(b[i]);
            }
            std::swap(fnow, fnxt);
        }
        printf("%d\n", (fnow[n] * Mat{{{0,0},{1,0}}}).a[0][0] * tot);
    }
}