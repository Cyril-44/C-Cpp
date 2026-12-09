#include <bits/stdc++.h>
constexpr int N = 105, M = 1e7;
struct Node {
    int v, c;
    bool operator<(const Node &o) const { return v < o.v; }
} a[M + 5];
int main() {
    int n, tot=0; int64_t m, sum = 0;
    scanf("%d%ld", &n, &m);
    for (int i = 1, h; i <= n; i++) {
        scanf("%d", &h); sum += h;
        --h;
        if (!h) { a[++tot] = {1, 1}; continue; }
        for (int l = 1, r, t = -1; l <= h; l = r + 1) {
            const int div = h / l;
            r = h / div;
            a[++tot] = {l, div - t};
            t = div;
        }
        a[++tot] = {h+1, -1};
    }
    std::sort(a+1, a+1+tot);
    int64_t cnt = 0, ans = 0;
    for (int i = 1; i <= tot; i++) {
        // k = [a[i].v, a[i+1].v), max{k | k*cnt - sum < M} ==> k_max = std::min((M-1+sum) / cnt, a[i].v)
        cnt += a[i].c;
        if (a[i].v != a[i+1].v) {
            int64_t lmt = (m - 1 + sum) / cnt;
            if (lmt >= a[i].v) {
                if (i == tot) ans = lmt;
                else ans = std::min(lmt, (int64_t)a[i+1].v-1);
            }
        }
    }
    printf("%ld\n", ans);
}