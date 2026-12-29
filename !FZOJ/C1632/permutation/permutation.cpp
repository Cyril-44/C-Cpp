#include <bits/stdc++.h>
constexpr int N = 2048;
int perm[24][4];
int a[24][N], n;
int main() {
    scanf("%d", &n);
    int m = 1 << 32 - __builtin_clz(n-1);
    std::iota(perm[0], perm[0]+4, 0);
    for (int i = 1; i < 24; i++) {
        memcpy(perm[i], perm[i-1], sizeof(int) * 4);
        std::next_permutation(perm[i], perm[i]+4);
    }
    for (int k = m; k > 0; k >>= 2) {
        if (k == 2) {
            for (int p = 0; p < 24; p++)
                for (int i = 0; i < m; i += 2) {
                    a[p][i+1] = a[p][i] + 1;
                    if (p & 1) std::swap(a[p][i], a[p][i+1]);
                }
            break;
        }
        for (int p = 0; p < 24; p++)
            for (int i = 0; i < m; i += k) {
                int base = a[p][i];
                for (int j = 0; j < 4; j++)
                    a[p][i + j * (k/4)] = base + perm[p][j] * (k/4);
            }
    }
    printf("24\n");
    for (int p = 0; p < 24; p++) {
        for (int i = 0; i < m; i++)
            if (a[p][i] < n)
                printf("%d ", a[p][i]);
        putchar('\n');
    }
                
}