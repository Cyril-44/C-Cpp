#include <bits/stdc++.h>
bool mp[6][6], cov[6][6];
int n, m;
bool dfs(int i, int j) {
    if (j == m) return dfs(i+1, 0);
    if (i == n) return true;
    if (cov[i][j]) return dfs(i, j+1);
    if (mp[i][j]) {
        if (mp[i+1][j] && !cov[i+1][j]) {
            cov[i][j] = cov[i+1][j] = true;
            if (dfs(i, j+1)) return true;
            cov[i][j] = cov[i+1][j] = false;
        }
        if (mp[i][j+1] && !cov[i][j+1]) {
            cov[i][j] = cov[i][j+1] = true;
            if (dfs(i, j+1)) return true;
            cov[i][j] = cov[i][j+1] = false;
        }
        return false;
    }
    return dfs(i, j+1);
}
int main() {
    scanf("%d%d", &n, &m);
    int ans = 0;
    for (int s = 0; s < (1 << n*m); s++) {
        int cnt[2]{};
        memset(mp, 0, sizeof mp);
        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++) {
                bool x = s >> i * m + j & 1;
                if (x) cnt[i+j&1]++, mp[i][j] = 1;
            }
        if (cnt[0] != cnt[1]) continue;
        memset(cov, 0, sizeof cov);
        ans += dfs(0, 0);
    }
    printf("%d\n", ans);
}