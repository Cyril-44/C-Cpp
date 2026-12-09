#include <bits/stdc++.h>
constexpr int N = 105;
int h[N];
int main() {
    int n;
    int64_t m;
    scanf("%d%ld", &n, &m);
    for (int i = 1; i <= n; i++)
        scanf("%d", &h[i]);
    const int mxh = *std::max_element(h+1, h+1+n);
    int64_t ans = 0;
    for (int64_t k = 1;; k++) {
        int64_t res = 0;
        for (int i = 1; i <= n; i++) {
            int tp = h[i] % k;
            res += tp ? k - tp : 0;
        }
        if (res < m) ans = k;
        else if (k > mxh) break;
    }
    printf("%ld\n", ans);
}