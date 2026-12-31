#include <bits/stdc++.h>
#define ll long long
using namespace std;
const int mod = 998244353;
int n, ans, cntz, cntu, m, sum1, sum2;
ll fac[2000005], inv[2000005], ifac[2000005];
char s[2000005];
ll C(int x, int y) {
    if (x < 0 || y < 0 || x < y) return 0;
    return fac[x] * ifac[y] % mod * ifac[x - y] % mod;
}
int main() {
    scanf("%s", s + 1);
    n = strlen(s + 1);
    fac[0] = fac[1] = inv[0] = inv[1] = ifac[0] = ifac[1] = 1;
    for (int i = 2; i <= 2000000; i++) {
        fac[i] = fac[i - 1] * i % mod;
        inv[i] = (mod - mod / i) * inv[mod % i] % mod;
        ifac[i] = ifac[i - 1] * inv[i] % mod;
    }
    for (int i = 1; i <= n; i++) {
        cntz += s[i] == '+';
        cntu += s[i] == '?';
    }
    m = cntz + cntu;
    for (int i = n; i >= 1; i--) {
        while (m >= i && m >= cntz) {
            sum1 = (sum1 + C(cntu, m - cntz)) % mod;
            sum2 = (sum2 + C(cntu - 1, m - cntz)) % mod;
            m--;
        }
        if (s[i] == '-')
            ans = (ans + sum1) % mod;
        else if (s[i] == '?')
            ans = (ans + sum2) % mod;
    }
    cout << ans << endl;
    return 0;
}