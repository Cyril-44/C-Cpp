#include <bits/stdc++.h>
constexpr int N = 1005;
char s[N][N], t[N][N];
int n, m;
int main() {
    int T;
    scanf("%d", &T);
    while (T--) {
        scanf("%d%d", &n, &m);
        for (int i = 1; i <= n; i++) scanf("%s", s[i]+1);
        for (int i = 1; i <= n; i++) scanf("%s", t[i]+1);
        for (int i = 1; i <= n; i++) for (int j = 1; j <= m; j++) s[i][j] ^= t[i][j];
        bool flg = true;
        for (int i = 1; flg && i <= n-3; i++)
            for (int j = 1; flg && j <= m-3; j++)
                if (s[i+1][j] ^ s[i+2][j] ^ s[i][j+1] ^ s[i][j+2] ^ s[i+3][j+1] ^ s[i+3][j+2] ^ s[i+1][j+3] ^ s[i+2][j+3])
                    flg = false;
        puts(flg ? "Yes" : "No");
    }
}