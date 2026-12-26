#include <bits/stdc++.h>
inline int64_t calc(int y, int x, int z) {
    if (!(x|y|z)) return 1;
    int64_t v = x*(x-1) + 2*y*(y-1LL) + 3*z*z + x*z*6 + x*y*4 + y*z*6;
    int64_t e = 2*x*(x-1) + 4*y*(y-1LL) + 3*(2*z-1)*z + 2*x*z*6 + 2*x*y*4 + 2*y*z*6;
    return e - v + 2;
}
int main() {
    int T, n, a, b, c;
    scanf("%d", &T);
    while (T--) {
        scanf("%d%d%d%d", &n, &a, &b, &c);
        for (int x = 0; x < a; x++)
            for (int z = c-1; z >= 0; z--) {
                int l = 0, r = b-1;
                while (l <= r) {
                    int mid = l + r >> 1;
                    if (calc(x, mid, z) < n) l = mid + 1;
                    else r = mid - 1;
                }
                if (l < b && calc(x, l, z) == n) printf("%d %d %d\n", x, l, z);
            }
        puts("---");
    }
}