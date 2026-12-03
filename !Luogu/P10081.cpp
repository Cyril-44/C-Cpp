#include <bits/stdc++.h>
constexpr int N = 500005, B = 700, INF = 1e9;
int m;
struct Sum1 {
    int64_t a[N], b[N / B + 1];
    void update(int p, int64_t x) { a[p] += x, b[p / B] += x; }
    int64_t sufSum(int p) {
        int64_t sum = 0;
        while (p % B != 0) sum += a[p++];
        for (int i = p / B; p <= m; p += B) sum += b[i++];
        return sum;
    }
} f1; // 维护扫到 R 时询问 [L,R] 的答案，下标是 [1,m]
struct Sum2 {
    int64_t a[N], b[N / B + 1];
    void updatePre(int p, int64_t x) {
        int j = B-1;
        for (int i = 1; j <= p; j += B) b[i] += x;
        for (++j; j <= p; j++) a[j] += x;
    }
    int64_t at(int p) { return a[p] + b[p / B]; }
} f2, f3; // 维护
struct Oper {
    int o, l, r, v;
} op[N];
struct Query {
    int l, r;
    bool operator<(const Query &o) const { return r < o.r; }
} que[N];
int c[N]; // 在时刻 i [L,R] 被完整覆盖的次数
int main() {
    std::cin.tie(nullptr) -> sync_with_stdio(false);
    int n, q; std::cin >> n >> m >> q;
    for (int i = 1; i <= m; i++) {
        std::cin >> op[i].o >> op[i].l >> op[i].r;
        if (op[i].o == 1) std::cin >> op[i].v;
    }
    for (int i = 1; i <= q; i++)
        std::cin >> que[i].l >> que[i].r;
    std::sort(que+1, que+1+q);

    for (int L = 1; L <= n; L += B) { // 对 [1,n] 分块，只处理 [l,r] 这一部分的贡献。
        const int R = std::min(n, L + B - 1);
        std::map<std::pair<int,int>, std::pair<int,int>> odt = {{{L, R}, {0, 0}}}; // 对于连续段 [l,r] 维护 (val, time)
        for (int i = 1; i <= m; i++) {
            c[i] = c[i-1]; // 继承
            const int ql = std::max(L, op[i].l), qr = std::min(R, op[i].r);
            if (ql > qr) continue;
            if (op[i].o == 1) {
                // 先清散块
                auto it = --odt.upper_bound({ql, INF});
                auto [l, r] = it->first;
                if (l < ql) {
                    odt[{l, ql-1}] = odt[{ql, r}] = it->second;
                    it = odt.erase(it);
                }
                if (r > qr) {
                    odt[{ql, qr}] = odt[{qr+1, r}] = it->second;
                    it = --odt.erase(it);
                }
                for (; it != odt.end(); it = odt.erase(it)) {
                    std::tie(l, r) = it->first;
                    if (l > qr) break;
                    auto [v, t] = it->second;
                    f1.update(t, v * (r - l + 1ll) * (c[i] - c[t]));
                    f2.updatePre(t, -v * (r - l + 1ll) * c[t]);
                    f3.updatePre(t, -v * (r - l + 1ll));
                }
                // 后加贡献
                odt[{ql, qr}] = {op[i].v, i};
                f2.updatePre(i, op[i].v * (r - l + 1ll) * c[i]);
                f3.updatePre(i, op[i].v * (r - l + 1ll));
            } else {
                if (ql == qr) ++c[i]; // 判断是不是整块
                else { // 散块暴力处理
                    auto it = --odt.upper_bound({ql, INF});
                    for (; it != odt.end(); ++it) {
                        auto [l, r] = it->first;
                        if (l > qr) break;
                        auto [v, t] = it->second;
                        l = std::max(l, ql), r = std::min(r, qr);
                        f1.update(t, v * (r - l + 1ll));
                    }
                }
            }
        }
    }
}