#include <bits/stdc++.h>
constexpr int N = 500005, INF = 1<<30;
#ifdef CLANGD
# define N 55
#endif
int x[N], h[N];
int lp[N], rp[N];
int l[N], r[N];
int ans[N];
std::vector<std::pair<int,int>> qry[N];
int n;
class SegTr {
    int mn[N << 2];
    void pushup(int u) { mn[u] = std::min(mn[u<<1], mn[u<<1|1]); }
    int L, R, X;
    void upd(int u, int l, int r) {
        if (l == r) { mn[u] = X; return; }
        int mid = l + r >> 1;
        if (L <= mid) upd(u<<1, l, mid);
        else upd(u<<1|1, mid+1, r);
        pushup(u);
    }
    int inq(int u, int l, int r) {
        if (L <= l && r <= R) return mn[u];
        int mid = l + r >> 1, res = INF;
        if (L <= mid) res = std::min(res, inq(u<<1, l, mid));
        if (mid < R) res = std::min(res, inq(u<<1|1, mid+1, r));
        return res;
    }
public:
    void build(int u=1, int l=1, int r=n) {
        mn[u] = INF;
        if (l == r) return;
        int mid = l + r >> 1;
        build(u<<1, l, mid), build(u<<1|1, mid+1, r);
    }
    void update(int p, int x=INF) { L=p, X=x; upd(1, 1, n); }
    int inquire(int l, int r) { L=l, R=r; return inq(1, 1, n); }
} f1;
struct BIT {
    int tr[N];
    void clear() { memset(tr, 0, sizeof tr); }
    void upd(int p, int x) { for (; p <= n; p += p & -p) tr[p] += x; }
    int inq(int p) { int res = 0; for (; p > 0; p -= p & -p) res += tr[p]; return res; }
} f2;
int main() {
    int q;  
    scanf("%d%d", &n, &q);
    for (int i = 1; i <= n; i++) scanf("%d%d", &x[i], &h[i]);
    for (int i = 1; i <= q; i++) {
        int l, r; scanf("%d%d", &l, &r);
        qry[r].emplace_back(l, i);
        ans[i] = r - l + 1;
    }
    x[0] = x[1], x[n+1] = x[n];
    for (int i = 1; i <= n; i++) {
        lp[i] = std::upper_bound(x, x+1+n, x[i] - h[i]) - x;
        rp[i] = std::lower_bound(x+1, x+2+n, x[i] + h[i]) - x - 1;
    }
    // for (int i = 1; i <= n; i++) fprintf(stderr, "%d %d\n", lp[i], rp[i]);
    auto func = [](int *a, int *p) {
        std::priority_queue<std::pair<int,int>> pq;
        f1.build();
        for (int i = 1; i <= n; i++) {
            while (!pq.empty()) {
                auto [v, u] = pq.top();
                if ((v = -v) > x[i]) break;
                pq.pop();
                f1.update(u);
            }
            a[i] = std::min(p[i], f1.inquire(p[i], i));
            f1.update(i, a[i]);
            pq.emplace(-(x[i] + h[i]), i);
        }
    };
    func(l, lp);
    std::reverse(rp+1, rp+1+n);
    std::reverse(x+1, x+1+n);
    std::reverse(h+1, h+1+n);
    for (int i = 1; i <= n; i++) x[i] = -x[i];
    for (int i = 1; i <= n; i++) rp[i] = n - rp[i] + 1;
    func(r, rp);
    std::reverse(r+1, r+1+n);
    for (int i = 1; i <= n; i++) r[i] = n - r[i] + 1;
    std::priority_queue<std::pair<int,int>> pq;
    // for (int i = 1; i <= n; i++) fprintf(stderr, "%d %d\n", l[i], r[i]);

    for (int i = 1; i <= n; i++) {
        f2.upd(l[i]+1, 1), f2.upd(i+1, -1);
        pq.emplace(-r[i], i);
        while (!pq.empty()) {
            auto [v, u] = pq.top();
            if ((v = -v) > i) break;
            pq.pop();
            f2.upd(l[u]+1, -1), f2.upd(u+1, 1);
        }
        for (auto [j, id] : qry[i])
            ans[id] -= f2.inq(j);
    }
    for (int i = 1; i <= q; i++)
        printf("%d\n", ans[i]);
}