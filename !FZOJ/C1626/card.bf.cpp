#include <bits/stdc++.h>
constexpr int N = 105;
struct Node {
    int a, b, c;
} d[N];
int main() {
    int n, A, B, C;
    scanf("%d%d%d%d", &n, &A, &B, &C);
    for (int i = 1; i <= n; i++)
        scanf("%d%d%d", &d[i].a, &d[i].b, &d[i].c);
    int ans = 0;
    for (int a = 1; a <= A; a++)
        for (int b = 1; b <= B; b++)
            for (int c = 1; c <= C; c++) {
                bool flg = true;
                for (int i = 1; i <= n; i++)
                    if ((a>d[i].a) + (b>d[i].b) + (c>d[i].c) < 2)
                        { flg = false; break; }
                ans += flg;
            }
    printf("%d\n", ans);
}