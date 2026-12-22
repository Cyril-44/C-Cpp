#include <bits/extc++.h>
constexpr int N = 200005, N2 = 60, N3 = 38;
using LL = long long;
using i128 = __int128;
LL a[N], b2[N2+2], b3[N3+1];
int f[N3+1][N2+2];
i128 s[N3+1][N2+2];
int main() {
    std::cin.tie(nullptr)->sync_with_stdio(false);
    std::map<int, int> mp;
    int T, n;
    std::cin >> T;
    b2[0] = b3[0] = 1;
    for (int i = 1; i <= N3; i++) b3[i] = b3[i-1] * 3;
    for (int i = 1; i <= N2; i++) b2[i] = b2[i-1] * 2;
    while (T--) {
        std::cin >> n;
        for (int i = 1; i <= n; i++)
            std::cin >> a[i];
        LL sum = std::accumulate(a+1, a+1+n, 0LL);
        memset(f, 0, sizeof f);
        bool flg = true;
        for (int i = 1; i <= n; i++) {
            int x = 0, y = 0;
            LL tp = sum;
            if (tp % a[i]) { flg = false; break; }
            tp /= a[i];
            while (tp % 3 == 0) ++x, tp /= 3;
            while (tp % 2 == 0) ++y, tp /= 2;
            if (tp > 1) { flg = false; break; }
            ++f[x][y];
        }
        if (!flg) { puts("No"); continue; }
        
        for (int i = N3; i >= 0; i--)
            for (int j = N2; j >= 0; j--) {
                s[i][j] = s[i+1][j] + s[i][j+1] - s[i+1][j+1] + (i128)f[i][j] * b3[N3-i] * b2[N2-j];
                if (s[i][j] )
            }
        if (s[0][0] != (i128)b2[N2] * b3[N3]) { puts("No"); continue; }
        
    }
}