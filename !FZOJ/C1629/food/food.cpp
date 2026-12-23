#include <bits/stdc++.h>
constexpr int N = 500005, M = 1000005;
int a[N], x[N], b[N], y[N], pa[M], pb[M];
int64_t sx[N], sy[N];
class SegTr {
#define mid ((l+r)>>1)
    using Max = std::pair<int64_t, int>;
    struct Node {
        Max mx; int64_t add;
        void pull(int64_t t) { mx.first += t, add += t; }
    } tr[N << 2];
    int L, R; int64_t X;
    void pushdown(int u) { if (tr[u].add) tr[u<<1].pull(tr[u].add), tr[u<<1|1].pull(tr[u].add), tr[u].add = 0; }
    void pushup(int u) { tr[u].mx = std::max(tr[u<<1].mx, tr[u<<1|1].mx); }
    void upd(int u, int l, int r) {
        if (L <= l && r <= R) return tr[u].pull(X);
        pushdown(u);
        if (L <= mid) upd(u<<1, l, mid);
        if (mid < R) upd(u<<1|1, mid+1, r);
        pushup(u);
    }
    Max inq(int u, int l, int r) {
        if (L <= l && r <= R) return tr[u].mx;
        pushdown(u);
        if (R <= mid) return inq(u<<1, l, mid);
        if (mid < L) return inq(u<<1|1, mid+1, r);
        return std::max(inq(u<<1, l, mid), inq(u<<1|1, mid+1, r));
    }
    void build(int u, int l, int r) {
        tr[u] = {{0, r}, 0};
        if (l == r) return;
        build(u<<1, l, mid), build(u<<1|1, mid+1, r);
    }
#undef mid
public:
    int n;
    void update(int l, int r, int64_t x) { L=l, R=r, X=x; upd(1, 1, n); }
    Max inquire(int l, int r) { L=l, R=r; return inq(1, 1, n); }
    void init(int _n) { n = _n; build(1, 1, n); }
} f; // DS 维护扫到 r 时每个 l 的选中 B[l..r] 后最大的贡献。
using Ans = std::tuple<int64_t,int,int,int,int>;
Ans solve(int64_t sx[], int pa[], int b[], int y[], int n, int m, int p, int q, bool flg) { // 以包含 a[p] 为基准，去 b 里面找，flg=1 表示调换了 a,b
    if (!m) return {0,0,0,0,0};
    f.init(m);
    static int stkl[N], stkr[N], ql[N], qr[N];
    int topl = 0, topr = 0;
    std::tuple<int64_t,int,int> mx;
    for (int j = 1; j <= m; j++) {
        f.update(1, j, y[j]);
        if (!pa[b[j]]) ql[j] = 0, qr[j] = n+1;
        else if (pa[b[j]] < p) ql[j] = pa[b[j]], qr[j] = n+1; // p 前面的限制，贡献是 -sx[ql[j]]
        else ql[j] = 0, qr[j] = pa[b[j]]; // p 后面的限制，贡献是 sx[qr[j]-1]
        for (; topl && ql[stkl[topl]] < ql[j]; topl--)
            f.update(stkl[topl-1]+1, stkl[topl], sx[ql[stkl[topl]]] - sx[ql[j]]);
        for (; topr && qr[stkr[topr]] > qr[j]; topr--)
            f.update(stkr[topr-1]+1, stkr[topr], -sx[qr[stkr[topr]]-1] + sx[qr[j]-1]);
        stkl[++topl] = j, stkr[++topr] = j;
        f.update(j, j, sx[qr[j]-1] - sx[ql[j]]);
        auto res = f.inquire(1, j);
        mx = std::max(mx, {res.first, res.second, j});
    }
    auto [ans, bl, br] = mx;
    int al = 0, ar = n+1;
    for (int i = bl; i <= br; i++)
        if (pa[b[i]]) {
            if (pa[b[i]] < p) al = std::max(al, pa[b[i]]);
            else ar = std::min(ar, pa[b[i]]);
        }
    ++al, --ar;
    bl += q, br += q;
    if (flg) return {ans, bl, br, al, ar};
    return {ans, al, ar, bl, br};
}
int main() {
    int n, m;
    scanf("%d%d", &n, &m);
    for (int i = 1; i <= n; i++) scanf("%d", &a[i]), pa[a[i]] = i;
    for (int i = 1; i <= n; i++) scanf("%d", &x[i]), sx[i] = sx[i-1] + x[i];
    for (int i = 1; i <= m; i++) scanf("%d", &b[i]), pb[b[i]] = i;
    for (int i = 1; i <= m; i++) scanf("%d", &y[i]), sy[i] = sy[i-1] + y[i];
    Ans ans = std::max(Ans(sx[n], 1, n, 0, 0), Ans(sy[m], 0, 0, 1, m));
    int px = 0, py = 0;
    for (int i = 1; i <= n; i++) if (sx[i] > sx[n] / 2) { px = i; break; }
    for (int i = 1; i <= m; i++) if (sy[i] > sy[m] / 2) { py = i; break; }
    int qb = pb[a[px]], qa = pa[b[py]];
    if (qb) ans = std::max({ans, solve(sx, pa, b, y, n, qb-1, px, 0, 0), solve(sx, pa, b+qb, y+qb, n, m-qb, px, qb, 0)});
    else ans = std::max(ans, solve(sx, pa, b, y, n, m, px, 0, 0));
    if (qa) ans = std::max({ans, solve(sy, pb, a, x, m, qa-1, py, 0, 1), solve(sy, pb, a+qa, x+qa, m, n-qa, py, qa, 1)});
    else ans = std::max(ans, solve(sy, pb, a, x, m, n, py, 0, 1));
    printf("%ld\n%d %d\n%d %d\n", std::get<0>(ans), std::get<1>(ans), std::get<2>(ans), std::get<3>(ans), std::get<4>(ans));
}