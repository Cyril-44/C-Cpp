#include <bits/stdc++.h>
constexpr int N = 105;
int a[N], pre[N];
int main() {
    std::cin.tie(nullptr)->sync_with_stdio(false);
    int n, q; std::cin >> n >> q;
    for (int i = 1; i <= n; i++) std::cin >> a[i];
    for (int i = 1; i <= n; i++) {
        pre[i] = n+1;
        for (int j = i+3; j <= n; j++) {
            bool flg = false;
            if (a[i] < a[j]) { // 2 4 1 3
                for (int k = i+1; !flg && k < j; k++) if (a[k] > a[j])
                    for (int l = k+1; !flg && l < j; l++) if (a[l] < a[i])
                        flg = true;
            } 
            else { // 3 1 4 2
                for (int k = i+1; !flg && k < j; k++) if (a[k] < a[j])
                    for (int l = k+1; !flg && l < j; l++) if (a[l] > a[i])
                        flg = true;
            }
            if (flg) { pre[i] = j; break; }
        }
    }
    for (int i = n-1; i >= 1; i--) pre[i] = std::min(pre[i], pre[i+1]);
    for (int i = 1; i <= n; i++) fprintf(stderr, "%d\n", pre[i]);
    while (q--) {
        int l, r; std::cin >> l >> r;
        int cnt = 0;
        for (int i = l; i <= r; i = pre[i])
            ++cnt;
        printf("%d\n", (r-l+1) - cnt);
    }
}