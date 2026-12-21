#include <bits/stdc++.h>
constexpr int N = 10005, M = 20005;
int a[N], x[N], b[N], y[N], pa[M], pb[M];
int64_t sx[N], sy[N];
/* struct BIT {
    int64_t tr[N], ftr[N];
    int n;
    void upd(int64_t *tr, int p, int64_t x) { for (; p <= n; p += p & -p) tr[p] += x; }
    int64_t sum(const int64_t *tr, int p) const { int64_t res = 0; for (; p > 0; p -= p & -p) res += tr[p]; return res; }
    void add(int p, int64_t x) { upd(tr, p, x), upd(ftr, p, (p-1LL) * x); }
    void add(int l, int r, int64_t x) { add(l, x), add(r+1, -x); }
    int64_t sum(int p) { return sum(tr, p) * 1LL * p - sum(ftr, p); }
    int64_t sum(int l, int r) { return sum(r) - sum(l-1); }
} f; */
class SegTr {
    using Max = std::pair<int64_t, int>;
    struct Node {
        Max mx; int64_t add;
        void pull(int64_t t) { mx.first += t, add += t; }
    } tr[N << 2];
    int L, R; int64_t X;
    void pushdown(int u) {
        if (tr[u].add) {
            tr[u<<1].pull(tr[u].add);
            tr[u<<1|1].pull(tr[u].add);
            tr[u].add = 0;
        }
    }
    void pushup(int u) { tr[u].mx = std::max(tr[u<<1].mx, tr[u<<1|1].mx); }
    void upd(int u, int l, int r) {
        if (L <= l && r <= R) return tr[u].pull(X);
        int mid = l + r >> 1; pushdown(u);
        if (L <= mid) upd(u<<1, l, mid);
        if (mid < R) upd(u<<1|1, mid+1, r);
        pushup(u);
    }
    Max inq(int u, int l, int r) {
        if (L <= l && r <= R) return tr[u].mx;
        int mid = l + r >> 1; pushdown(u);
        if (R <= mid) return inq(u<<1, l, mid);
        if (mid < L) return inq(u<<1|1, mid+1, r);
        return std::max(inq(u<<1, l, mid), inq(u<<1|1, mid+1, r));
    }
    void build(int u, int l, int r) {
        tr[u] = {{-(1LL<<60), r}, 0};
        if (l == r) return;
        int mid = l + r >> 1;
        build(u<<1, l, mid), build(u<<1|1, mid+1, r);
    }
public:
    int n;
    void update(int l, int r, int64_t x) { L=l, R=r, X=x; upd(1, 1, n); }
    Max inquire(int l, int r) { L=l, R=r; return inq(1, 1, n); }
    void init(int _n) { n = _n; build(1, 1, n); }
} f; // DS 维护扫到 r 时每个 l 的选中 B[l..r] 后最大的贡献。
void solve(int a[], int b[], int y[], int64_t sy[], int pa[], int n, int m, int p) { // 以包含 a[p] 为基准，去 b 里面找
    f.init(n);
    static int stau[N], stad[N], q[N];
    int topu = 0, topd = 0;
    for (int j = 1; j <= m; j++) {
        f.update(j, m, y[j]);
        q[j] = pa[b[j]];
        assert(q[j] != p);
        if (q[j] < p) {
            while (topu && q[stau[topu]] > q[j]) {
                f.update(stau[topu], m, -sy[q[stau[topu]]] + sy[q[stau[topu - 1]]]);
                --topu;
            }
            stau[++topu] = j;
            f.update(j, m, q[j]);
        } else {
            while (topd && q[stad[topd]] < q[j]) {
                f.update(stad[topd], m, sy[q[stad[topd]]] - sy[q[stad[topd - 1]]]);
                --topd;
            }
            stad[++topd] = j;
        }
    }
}
int main() {
    int n, m;
    scanf("%d%d", &n, &m);
    for (int i = 1; i <= n; i++) scanf("%d", &a[i]), pa[a[i]] = i;
    for (int i = 1; i <= n; i++) scanf("%d", &x[i]), sx[i] = sx[i-1] + x[i];
    for (int i = 1; i <= m; i++) scanf("%d", &b[i]), pb[b[i]] = i;
    for (int i = 1; i <= m; i++) scanf("%d", &y[i]), sy[i] = sy[i-1] + y[i];
    int l1=0, r1=0, l2=0, r2=0; int64_t ans = 0;
    if (sx[n] > ans) ans = sx[n], l1=1, r1=n, l2=0, r2=0;
    if (sy[m] > ans) ans = sy[m], l1=0, r1=0, l2=1, r2=m;
    int px = 0, py = 0;
    for (int i = 1; i <= n; i++) if (sx[i] > sx[n] / 2) { px = i; break; }
    for (int i = 1; i <= m; i++) if (sy[i] > sy[n] / 2) { py = i; break; }
    int qb = pb[a[px]], qa = pa[b[py]];
    static int sta1[N], sta2[N]; int top = 0;
    for (int i = 1; i <= n; i++) {
        
    }
    printf("%ld\n%d %d\n%d %d\n", ans, l1, r1, l2, r2);
}