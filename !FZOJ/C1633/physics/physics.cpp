#include <bits/stdc++.h>
constexpr int N = 2000005, MOD = 998244353;
char s[N];
int qsum[N], psum[N], nsum[N];
struct Mint {
    Mint& operator+=(const Mint o) { if ((val += o.val) >= MOD) val -= MOD; return *this; }
    Mint& operator-=(const Mint o) { if ((val -= o.val) < 0) val += MOD; return *this; }
    Mint& operator*=(const Mint o) { val = 1ull * val * o.val % MOD; return *this; }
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
} fac[N], ifac[N];
inline Mint C(int n, int m) {
    if (n < 0 || m < 0 || n < m) return 0;
    return fac[n] * ifac[m] * ifac[n-m];
}
int main() {
    scanf("%s", s+1);
    int n = strlen(s+1);
    fac[0] = 1;
    for (int i = 1; i <= n; i++) fac[i] = fac[i-1] * i;
    ifac[n] = fac[n].pow(MOD - 2);
    for (int i = n; i >= 1; i--) ifac[i-1] = ifac[i] * i;
    for (int i = 1; i <= n; i++) {
        qsum[i] = qsum[i-1] + (s[i] == '?');
        psum[i] = psum[i-1] + (s[i] == '+');
        nsum[i] = nsum[i-1] + (s[i] == '-');
    }

    Mint ans;
    for (int i = psum[n]; i <= n - nsum[n]; i++) {
        int qn = n-i - nsum[n];
        // for (int j = std::max(0, qn - (qsum[n]-qsum[i])); j <= qsum[i] && j <= qn; j++) {
        //     ans += (nsum[i] + j) * C(qsum[i], j) * C(qsum[n] - qsum[i], qn - j);
        //     fprintf(stderr, "%d, %d: %d\n", i, j, C(qsum[i], j) * C(qsum[n] - j, qn - j));
        // }
        ans += nsum[i] * C(qsum[n], qn) + qsum[i] * C(qsum[n] - 1, qn - 1);
    }
    printf("%d\n", ans);
}