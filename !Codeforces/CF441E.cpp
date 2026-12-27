#include <bits/stdc++.h>
constexpr int N = 256;
long double f[2][N+1][N], g[2][N+1][N];
inline void init(int x) {
    int low = x & 0xff;
    bool flg = x >> 8 & 1;
    int cnt = 1;
    for (int i = 9; i <= 30; i++, cnt++)
        if ((x >> i & 1) != flg) break;
    f[flg][cnt][low] = 1;
}
int main() {
    int x, k, p;
    scanf("%d%d%d", &x, &k, &p);
    init(x);
    while (k--) {
        memset(g, 0, sizeof g);
        for (int o : {0,1}) for (int i = 0; i < N; i++) for (int j = 0; j < N; j++) {
            // *2
            bool no = j >> 7 & 1;
            int nj = (j << 1) & 0xff;
            if (no != o) g[no][1][nj] += f[o][i][j] * p / 100;
            else g[no][i+1][nj] += f[o][i][j] * p / 100;
            // +1
            if (j+1 == N) {
                if (o == 0) g[1][1][0] += f[o][i][j] * (100 - p) / 100;
                else g[0][i][0] += f[o][i][j] * (100 - p) / 100;
            } else g[o][i][j+1] += f[o][i][j] * (100 - p) / 100;
        }
        memcpy(f, g, sizeof g);
    }
    long double ex = 0;
    for (int o : {0,1}) for (int i = 0; i < N; i++) for (int j = 0; j < N; j++) {
        int cnt = j ? __builtin_ctz(j) : o ? 8 : 8 + i;
        ex += f[o][i][j] * cnt;
    }
    printf("%.15Lf\n", ex);
}