#include <bits/stdc++.h>
constexpr int N = 1000005, MOD = 998244353;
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
} f[N];
char s[N];
int nxt[N][3];
int main() {
    int T, n;
    scanf("%d", &T);
    while (T--) {
        scanf("%d %s", &n, s+1);
        s[0] = '(';
        nxt[n+1][0] = nxt[n+1][1] = nxt[n+1][2] = nxt[n+2][0] = nxt[n+2][1] = nxt[n+2][2] = n+2;
        for (int i = n; i >= 1; i--) {
            nxt[i][0] = s[i] == '(' ? i : nxt[i+2][0];
            nxt[i][1] = s[i] == ')' ? i : nxt[i+2][1];
            nxt[i][2] = s[i-1] == '(' && s[i] == ')' ? i : nxt[i+2][2];
        }
        memset(f, 0, sizeof(Mint) * (n+4));
        f[0] = 1;
        for (int i = 0; i < n; i++) {
            if (s[i] == ')') {
                f[nxt[i+1][0]] += f[i];
                f[nxt[i+1][1]] += f[i];
            } else {
                f[nxt[i+1][0]] += f[i];
                f[nxt[i+1][2]] += f[i];
            }
        }
        Mint ans = f[n];
        bool ok = s[n] == '(';
        for (int i = n-2; i >= 0; i -= 2) {
            if (s[i] == ')' || s[i+1] == ')' || ok) ans += f[i];
            ok |= s[i] == '(' && s[i+1] == ')';
        }
        printf("%d\n", ans);
    }
}
