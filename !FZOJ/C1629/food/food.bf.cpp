#include <bits/stdc++.h>
constexpr int N = 10005, M = 20005;
int a[N], x[N], b[N], y[N], pa[M], pb[M];
int64_t sx[N], sy[N];
int pre[N], suf[N];
std::bitset<N> bs;
struct Node {
    int pre, nxt;
} list[N];
struct ComparY {
    int64_t sum;
    int l, r;
    bool operator<=(const ComparY &o) const {
        return sum <= o.sum;
    }
    void upd(const ComparY &o) {
        if (*this <= o) *this = o;
    }
    ComparY() : sum(), l(), r() {}
    ComparY(int pre, int nxt) : sum(sy[nxt-1] - sy[pre]), l(pre+1), r(nxt-1) {}
};
int main() {
    int n, m;
    scanf("%d%d", &n, &m);
    for (int i = 1; i <= n; i++) scanf("%d", &a[i]), pa[a[i]] = i;
    for (int i = 1; i <= n; i++) scanf("%d", &x[i]), sx[i] = sx[i-1] + x[i];
    for (int i = 1; i <= m; i++) scanf("%d", &b[i]), pb[b[i]] = i;
    for (int i = 1; i <= m; i++) scanf("%d", &y[i]), sy[i] = sy[i-1] + y[i];
    int l1=0, r1=0, l2=0, r2=0; int64_t ans = 0;
    bs.set(0), bs.set(m+1);
    for (int i = 1; i <= n; i++)
        if (pb[a[i]]) bs.set(pb[a[i]]);
    for (int i = 1; i <= n; i++) {
        ComparY mx;
        int prev = 0;
        while (prev != m+1) {
            int next = bs._Find_next(prev);
            list[prev].nxt = next;
            list[next].pre = prev;
            mx.upd(ComparY(prev, next));
            prev = next;
        }
        for (int j = n; j >= i; j--) {
            int64_t now = sx[j] - sx[i-1] + mx.sum;
            if (now > ans) ans = now, l1=i, r1=j, l2=mx.l, r2=mx.r;
            int p = pb[a[j]];
            if (p) {
                list[list[p].pre].nxt = list[p].nxt;
                list[list[p].nxt].pre = list[p].pre;
                mx.upd(ComparY(list[p].pre, list[p].nxt));
            }
        }
        if (pb[a[i]]) bs.reset(pb[a[i]]);
    }
    if (sx[n] > ans) ans = sx[n], l1=1, r1=n, l2=0, r2=0;
    if (sy[m] > ans) ans = sy[m], l1=0, r1=0, l2=1, r2=m;
    printf("%ld\n%d %d\n%d %d\n", ans, l1, r1, l2, r2);
}