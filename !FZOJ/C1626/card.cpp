#include <bits/stdc++.h>
constexpr int N = 700005;
#ifdef CLANGD
# define N 15
#endif
struct Node {
    int a, b, c;
    bool operator<(const Node &o) const {
        return a < o.a;
    }
} d[N];
struct PQ {
    std::priority_queue<int> q, dq;
    void push(int x) { q.push(x); }
    void erase(int x) { dq.push(x); }
    int top() {
        while (!dq.empty() && q.top() == dq.top()) q.pop(), dq.pop();
        return q.top();
    }
} qb, qc;
int B;
struct SegTr {
    struct Node {
        int64_t sum;
        int mn, mx, add;
        bool same = true;
        void pull(int t, int l) { mn += t, mx += t, add += t, sum += 1LL * t * l; }
    } tr[N << 2];
    void pushup(int u) {
        tr[u].sum = tr[u<<1].sum + tr[u<<1|1].sum;
        tr[u].mn = std::min(tr[u<<1].mn, tr[u<<1|1].mn);
        tr[u].mx = std::max(tr[u<<1].mx, tr[u<<1|1].mx);
        tr[u].same = tr[u<<1].same && tr[u<<1|1].same && tr[u<<1].mn == tr[u<<1|1].mn;
    }
    void pushdown(int u, int ll, int lr) {
        if (tr[u].add) {
            tr[u<<1].pull(tr[u].add, ll);
            tr[u<<1|1].pull(tr[u].add, lr);
            tr[u].add = 0;
        }
    }
    int L, R, X;
    void upd(int u, int l, int r) {
        if (tr[u].mn >= X) return;
        if (L <= l && r <= R && tr[u].same)
            return tr[u].pull(X - tr[u].mn, r-l+1);
        int mid = l + r >> 1;
        pushdown(u, mid - l + 1, r - mid);
        if (L <= mid) upd(u<<1, l, mid);
        if (mid < R) upd(u<<1|1, mid+1, r);
        pushup(u);
    }
    int64_t inq(int u, int l, int r) {
        if (L <= l && r <= R) {
            if (tr[u].mn >= X) return tr[u].sum;
            if (tr[u].mx < X) return X * (r - l + 1LL);
        }
        int mid = l + r >> 1; int64_t res = 0;
        pushdown(u, mid - l + 1, r - mid);
        if (L <= mid) res += inq(u<<1, l, mid);
        if (mid < R) res += inq(u<<1|1, mid+1, r);
        return res;
    }
    void chkmax(int l, int r, int x) { L=l, R=r, X=x; upd(1, 1, B); }
    int64_t inquire(int l, int r, int x) { if(l>r)return 0; L=l, R=r, X=x; return inq(1, 1, B); }
} f;
int main() {
    int n, A, C;
    scanf("%d%d%d%d", &n, &A, &B, &C);
    for (int i = 1; i <= n; i++) {
        scanf("%d%d%d", &d[i].a, &d[i].b, &d[i].c);
        qb.push(d[i].b), qc.push(d[i].c);
    }
    qb.push(0), qc.push(0);
    std::sort(d+1, d+1+n);
    int64_t ans = 0;
    for (int a = 1, i = 1; a <= A; a++) {
        int mb = qb.top(), mc = qc.top();
        ans += 1LL * C * (B - mb) - f.inquire(mb+1, B, mc);
        for (; i <= n && d[i].a == a; i++) {
            qb.erase(d[i].b), qc.erase(d[i].c);
            f.chkmax(1, d[i].b, d[i].c);
        }
    }
    printf("%ld\n", ans);
}