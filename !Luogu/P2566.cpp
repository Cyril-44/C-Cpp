#include <bits/stdc++.h>
constexpr int N = 12, D = 9;
int v[N];
char mp[N][N];
int mask[N][N], f[N][N][1 << D];
int main() {
    int n, m, d;
    scanf("%d%d%d", &n, &m, &d);
    for (int i = 0; i < d; i++) scanf("%d", &v[i]);
    for (int i = 1; i <= n; i++) scanf("%s", mp[i] + 1);
    for (int i = 1; i <= n; i++)
        for (int j = m; j >= 1; j--) {
            mask[i][j] = mask[i][j+1];
            if (mp[i][j] >= '1' && mp[i][j] <= '9')
                mask[i][j] |= 1 << (mp[i][j] - '1');
        }
    int ans = 0;
    for (int x = 1; x <= n; x++)
        for (int y = 1; y <= m; y++) if (mp[x][y] == '0') {
            memset(f, -1, sizeof f);
            f[x][y][0] = 0;
            std::queue<std::tuple<int,int,int>> que;
            que.emplace(x, y, 0);
            while (!que.empty()) {
                auto [x, y, s] = que.front(); que.pop();
                for (auto [tx, ty] : {std::pair<int,int>{x-1,y},{x,y-1},{x+1,y},{x,y+1}})
                    if (tx >= 1 && tx <= n && ty >= 1 && ty <= m && mp[tx][ty] == '0') {
                        int ts = s;
                        if (tx != x) ts ^= mask[std::min(x, tx)][ty];
                        if (f[tx][ty][ts] == -1)
                            que.emplace(tx, ty, ts), f[tx][ty][ts] = f[x][y][s] + 1;
                    }
            }
            for (int s = 0; s < (1<<d); s++) if (f[x][y][s] != -1) {
                int val = 0;
                for (int i = 0; i < d; i++)
                    if (s >> i & 1) val += v[i];
                ans = std::max(ans, val - f[x][y][s]);
            }
        }
    printf("%d\n", ans);
}
