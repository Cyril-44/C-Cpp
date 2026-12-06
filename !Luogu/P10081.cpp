#include <bits/stdc++.h>
constexpr int N = 500005, B = 4, SH = 9, INF = 1e9;
#ifdef CLANGD
# define N 1
#endif
struct Sum1 {
    int64_t a[N + (1<<SH)], b[(N>>SH)+1];
    int lmt;
    void update(int p, int64_t x) { a[p] += x, b[p >> SH] += x; }
    int64_t sufSum(int p) const {
        int64_t sum = 0;
        while (p & ((1<<SH)-1)) sum += a[p++];
        for (int i = p >> SH; i <= lmt; i++) sum += b[i];
        return sum;
    }
    void init(int m) { lmt = m >> SH; }
} f1; // 维护扫到 R 时询问 [L,R] 的答案，下标是 [1,m]
struct Sum2 {
    int64_t a[N][2], b[(N>>SH)+1][2];
    void clear() { memset(a, 0, sizeof a); memset(b, 0, sizeof b); }
    void updatePre(int p, int64_t x, int t) {
        if (!x) return;
        // fprintf(stderr, "\e[32mDS2: pre %d += %ld, under time %d\e[0m\n", p, x, t);
        const int64_t y = x * t;
        for (int i = 0; i < (p>>SH); i++) b[i][0] += x, b[i][1] += y;
        for (int j = p>>SH<<SH; j <= p; j++) a[j][0] += x, a[j][1] += y;
    }
    int64_t at(int p, int t) const { return (a[p][0] + b[p>>SH][0]) * t - (a[p][1] + b[p>>SH][1]); }
} f2; // 维护
struct Oper {
    int o, l, r, v;
} op[N];
struct Query {
    int l, r, id;
    bool operator<(const Query &o) const { return r < o.r; }
} que[N];
struct Tag {
    int64_t v;
    int p;
} tag[N];
int64_t ans[N];
int main() {
    std::cin.tie(nullptr) -> sync_with_stdio(false);
    int n, m, q; std::cin >> n >> m >> q;
    f1.init(m);
    for (int i = 1; i <= m; i++) {
        std::cin >> op[i].o >> op[i].l >> op[i].r;
        if (op[i].o == 1) std::cin >> op[i].v;
    }
    for (int i = 1; i <= q; i++)
        std::cin >> que[i].l >> que[i].r, que[i].id = i;
    std::sort(que+1, que+1+q);

{ // 对 [1,n] 分块，先处理所有散块询问，和整纯色块询问
    std::map<std::pair<int,int>, std::pair<int,int>> odt = {{{1, n}, {0, 0}}}; // 对于连续段 [l,r] 维护 (time, val)
    auto locate = [&](int p) { return --odt.upper_bound({p, INF}); }; // 找到包含 p 的段
    auto inquireBF = [&](int ql, int qr) {
        auto it = locate(ql);
        for (; it != odt.end(); ++it) {
            auto [l, r] = it->first;
            if (l > qr) break;
            auto [t, v] = it->second;
            l = std::max(l, ql), r = std::min(r, qr);
            f1.update(t, v * (r - l + 1LL));
        }
    };
    for (int i = 1, j = 1; i <= m && j <= q; i++) {
        const int ql = op[i].l, qr = op[i].r;
        int bl = ql / B, br = qr / B;
        if (op[i].o == 1) {
                // 先清散块
                auto it = locate(ql);
                const auto [l, r] = it->first;
                const auto dat = it->second;
                if (l <= ql && r >= qr) {
                    odt.erase(it);
                    if (l < ql) odt[{l, ql-1}] = dat;
                    if (r > qr) odt[{qr+1, r}] = dat;
                } else {
                    auto it2 = locate(qr);
                    assert(it != it2);
                    auto [l2, r2] = it2->first;
                    auto dat2 = it2->second;
                    odt.erase(it2), it = odt.erase(it);
                    if (l < ql) odt[{l, ql-1}] = dat;
                    if (r2 > qr) odt[{qr+1, r2}] = dat2;
                    for (; it != odt.end() && it->first.first <= qr; it = odt.erase(it));
                }
                // 后加贡献
                odt[{ql, qr}] = {i, op[i].v};
                const int64_t bv = 1LL * op[i].v * B;
                tag[bl] = (ql == B*bl && qr >= B*(bl+1)-1) ? Tag{bv, i} : Tag{};
                tag[br] = (ql <= B*br && qr == B*(br+1)-1) ? Tag{bv, i} : Tag{};
                for (int b = bl+1; b < br; b++) tag[b] = {bv, i};
        } else {
            if (bl == br) {
                if (ql == B*bl && qr == B*(br+1)-1)
                    { if (tag[bl].v) f1.update(tag[bl].p, tag[bl].v); }
                else inquireBF(ql, qr);
            } else {
                if (ql == B*bl) --bl;
                else inquireBF(ql, B*(bl+1)-1);
                if (qr == B*(br+1)-1) ++br;
                else inquireBF(br*B, qr);
                for (int b = bl+1; b < br; b++)
                    if (tag[b].v) f1.update(tag[b].p, tag[b].v);
            }
        }
        for (; j <= q && que[j].r == i; j++)
            ans[que[j].id] += f1.sufSum(que[j].l);
    }
    // for (int i = 1; i <= q; i++) fprintf(stderr, "%lld%c", ans[i], " \n"[i==q]);
}

    for (int L=0, R=B-1; L <= n; L+=B, R+=B) { // 然后处理整混色块，只处理 [l,r] 这一部分的贡献。
        f2.clear();
        std::map<std::pair<int,int>, std::pair<int,int>> odt = {{{L, R}, {0, 0}}}; // 对于连续段 [l,r] 维护 (time, val, c[time])
        auto locate = [&](int p) { return --odt.upper_bound({p, INF}); }; // 找到包含 p 的段
        bool same = true; // 纯色块标记
        int c = 0; // 在时刻 i [L,R] 被完整覆盖的次数
        for (int i = 1, j = 1; i <= m && j <= q; i++) {
            const int ql = std::max(L, op[i].l), qr = std::min(R, op[i].r);
            if (ql <= qr) {
                if (op[i].o == 1) {
                    // 先清散块
                    auto it = locate(ql);
                    auto [l, r] = it->first;
                    auto [t1, v1] = it->second;
                    if (l <= ql && r >= qr) {
                        if (!same) f2.updatePre(t1, -v1 * (qr - ql + 1LL), c);
                        it = odt.erase(it);
                        if (l < ql) odt[{l, ql-1}] = {t1, v1};
                        if (r > qr) odt[{qr+1, r}] = {t1, v1};
                    } else {
                        auto it2 = locate(qr);
                        assert(it != it2);
                        auto [l2, r2] = it2->first;
                        auto [t2, v2] = it2->second;
                        if (!same)
                            f2.updatePre(t1, -v1 * (r - ql + 1LL), c),
                            f2.updatePre(t2, -v2 * (qr - l2 + 1LL), c);
                        odt.erase(it2), it = odt.erase(it);
                        if (l < ql) odt[{l, ql-1}] = {t1, v1};
                        if (r2 > qr) odt[{qr+1, r2}] = {t2, v2};
                        for (; it != odt.end() && it->first.first <= qr; it = odt.erase(it)) {
                            auto [ll, rr] = it->first; auto [tt, vv] = it->second;
                            f2.updatePre(tt, -vv * (rr - ll + 1LL), c);
                        }
                    }
                    // 后加贡献
                    same = ql == L && qr == R;
                    odt[{ql, qr}] = {i, op[i].v};
                    if (!same) f2.updatePre(i, op[i].v * (qr - ql + 1LL), c);
                } else {
                    if (ql == L && qr == R && !same) ++c; // 判断是不是整混色块
                }
            }
            for (; j <= q && que[j].r == i; j++)
                ans[que[j].id] += f2.at(que[j].l, c);
        }
    }
    for (int i = 1; i <= q; i++) printf("%lld\n", ans[i]);
}