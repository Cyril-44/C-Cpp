#include <bits/stdc++.h>
constexpr int N = 1005, M = 500005;
#ifdef CLANGD
# define M 55
#endif
int n;
struct Op { int x1, y1, x2, y2, k; };
inline void apply(int64_t s[N][N], const Op& o, int f = 1) {
    s[o.x1][o.y1] += o.k * f, s[o.x1][o.y2+1] -= o.k * f, s[o.x2+1][o.y1] -= o.k * f, s[o.x2+1][o.y2+1] += o.k * f;
}
inline void presum(int64_t s[N][N]) {
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= n; j++)
            s[i][j] += s[i-1][j] + s[i][j-1] - s[i-1][j-1];
}
int64_t s[N][N], f[N][N];
std::vector<Op> ops[M];
int col[N][N], ans[N][N];
std::vector<std::tuple<int,int,int,int>> row[N];
std::vector<std::tuple<int,int,int>> evt[M*2];
struct BIT {
    int64_t tr[N];
    void upd(int p, int x) { for (; p <= n; p += p & -p) tr[p] += x; }
    int64_t sum(int p) { int64_t res = 0; for (; p > 0; p -= p & -p) res += tr[p]; return res; }
} fs;
int main() {
    std::cin.tie(nullptr) -> sync_with_stdio(false);
    int q; std::cin >> n >> q;
    for (int i = 1; i <= q; i++) {
        Op op; int c;
        std::cin >> op.x1 >> op.y1 >> op.x2 >> op.y2 >> c >> op.k;
        ops[c].push_back(op);
        apply(s, op);
        row[op.x1].emplace_back(c, op.y1, op.y2, op.k);
        row[op.x2+1].emplace_back(c, op.y1, op.y2, -op.k);
    }
    presum(s);
    for (int k = 19; k >= 0; k--) {
        memset(f, 0, sizeof f);
        for (int c = 1; c <= q; c++)
            for (const auto &op : ops[c])
                apply(f, op, (c >> k & 1) ? 1 : -1);
        presum(f);
        for (int i = 1; i <= n; i++)
            for (int j = 1; j <= n; j++)
                col[i][j] |= (f[i][j] > 0) << k;
    }
    for (int i = 1; i <= n+1; i++) {
        for (const auto &[c, l, r, k] : row[i])
            evt[c].emplace_back(l, r, k); // 代表 [l,r] += k
        if (i == n+1) break;
        for (int j = 1; j <= n; j++)
            evt[col[i][j]].emplace_back(i, j, 0); // 代表查询 ans[i][j]
    }
    memset(ans, -1, sizeof ans);
    for (int c = 1; c <= q; c++) {
        for (const auto &[l, r, k] : evt[c]) {
            if (k) fs.upd(l, k), fs.upd(r+1, -k);
            else if (2 * fs.sum(r) > s[l][r]) ans[l][r] = c;
        }
    }
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++)
            printf("%d ", ans[i][j]);
        putchar('\n');
    }
}