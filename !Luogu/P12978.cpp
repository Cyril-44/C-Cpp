#include <bits/stdc++.h>
constexpr int N = 100005, M = 300005, B = 400;
#ifdef CLANGD
# define N 15
# define M 35
# define B 3
#endif
struct Node1 { int y, v, t, w; };
std::vector<Node1> large[N]; // 大块处理，x 是下标，当前是 (x,y)，每次 y -= v，x += t。
struct Node2 {
    int y, v; int64_t w;
    bool operator<(const Node2& o) const { return y < o.y || (y == o.y && v > o.v); }
    inline int operator()(int x) { return y - x * v; }
};
std::vector<Node2> small[B]; // 小块处理，t 是下标，存 (_, y) 状态。
struct Query {
    int x, l, r, id;
    bool operator<(const Query &o) const { return x < o.x; }
} q[M];
int64_t ans[M];
int n;
struct BIT {
    int64_t tr[N];
    int hist[N][2], top;
    void upd(int p, int x, bool rec = true) {
        if (rec) hist[++top][0] = p, hist[top][1] = x;
        for (; p <= n; p += p & -p) tr[p] += x;
    }
    int64_t sum(int p) {
        int64_t res = 0;
        for (; p > 0; p -= p & -p) res += tr[p];
        return res;
    }
    void clear() { for (; top; top--) upd(hist[top][0], -hist[top][1], false); }
} fs;
int pos[N];
struct Intersect {
    int nume, deno, i, j;
    bool operator<(const Intersect &o) const {
        return nume * o.deno < deno * o.nume || nume * o.deno == deno * o.nume && (i < o.i || i == o.i && j < o.j);
    }
} a[B*B];
int main() {
    int m;
    scanf("%d%d", &n, &m);
    large[0].reserve(n);
    for (int i = 1; i <= n; i++) {
        int y, v, t, w;
        scanf("%d%d%d%d", &y, &v, &t, &w);
        if (v >= B || t >= B) large[0].push_back({y, v, t, w});
        else small[t].push_back({y, v, w});
    }
    for (int i = 1; i <= m; i++) {
        scanf("%d%d%d", &q[i].x, &q[i].l, &q[i].r);
        q[i].id = i;
    }
    std::sort(q+1, q+1+m);
    for (int x = 0, i = 1; x <= n; x++) { // 处理大块
        if (i > m) break;
        const bool need = q[i].x == x;
        for (const auto &p : large[x]) {
            if (need) fs.upd(p.y, p.w);
            const int nx = x + p.t, ny = p.y - p.v;
            if (nx <= n && ny >= 1) large[nx].push_back({ny, p.v, p.t, p.w});
        }
        if (need) {
            for (; i <= m && q[i].x == x; i++)
                ans[q[i].id] += fs.sum(q[i].r) - fs.sum(q[i].l-1);
            fs.clear();
        }
        std::vector<Node1>().swap(large[x]);
    }
    for (int t = 1; t < B; t++) { // 处理小块
        { // 先合并相同直线
            std::sort(small[t].begin(), small[t].end());
            int ly = -1, lv = -1, top = 0;
            for (const auto &p : small[t])
                if (p.y == ly && p.v == lv) small[t][top-1].w += p.w;
                else small[t][top++] = p, ly = p.y, lv = p.v;
            small[t].resize(top);
            std::iota(pos, pos + top, 0);
        }
        for (int L = 0; L < (int)small[t].size(); L += B) {
            int R = std::min(L+B, (int)small[t].size());
            for (int i = L+1; i < R; i++) small[t][i].w += small[t][i-1].w;
            int top = 0;
            for (int i = L; i < R; i++)
                for (int j = i+1; j < R; j++)
                    if (small[t][i].y < small[t][j].y && small[t][i].v < small[t][j].v)
                        a[++top] = {small[t][j].y - small[t][i].y, small[t][j].v - small[t][i].v, i, j};
            std::sort(a+1, a+1+top);
            auto presum = [&](int i) -> int64_t& {
                static int64_t zero = 0;
                return i == L-1 ? zero : small[t][i].w;
            };
            for (int x = t, ox = 1, i = 1, j = 1; x <= n; x += t, ox++) { // x = t, 2t, ... 对应 y - v, y - 2v, ...
                if (i > m) break;
                for (; j <= top && a[j].nume <= ox * a[j].deno; j++) {
                    int &pi = pos[a[j].i], &pj = pos[a[j].j];
                    assert(pi+1 == pj);
                    presum(pi) = presum(pi-1) + presum(pi+1) - presum(pi);
                    std::swap(presum(pi), presum(pj));
                    std::swap(small[t][pi], small[t][pj]);
                    std::swap(pi, pj);
                }
                while (i <= m && q[i].x < x) ++i;
                for (; i <= m && q[i].x == x; i++) {
                    int l = L, r = R - 1;
                    while (l <= r) {
                        int mid = l + r >> 1;
                        if (small[t][mid](ox) < q[i].l) l = mid + 1;
                        else r = mid - 1;
                    }
                    ans[q[i].id] -= presum(r);
                    for (l = L, r = R - 1; l <= r; ) {
                        int mid = l + r >> 1;
                        if (small[t][mid](ox) <= q[i].r) l = mid + 1;
                        else r = mid - 1;
                    }
                    ans[q[i].id] += presum(r);
                }
            }
        }
    }
    for (int i = 1; i <= m; i++)
        printf("%lld\n", ans[i]);
}