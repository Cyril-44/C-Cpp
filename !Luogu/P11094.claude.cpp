#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N = 500005, INF = 1e9;
int n, q;
ll x[N], h[N];
int lp[N], rp[N], A[N], B[N];

struct Seg { // 单点赋值, 区间最小
    int sz; vector<int> t;
    void init(int n_) { sz = 1; while (sz < n_ + 2) sz <<= 1; t.assign(2 * sz, INF); }
    void set(int p, int v) { p += sz; t[p] = v; for (p >>= 1; p; p >>= 1) t[p] = min(t[2*p], t[2*p+1]); }
    int qry(int l, int r) {
        int res = INF;
        for (l += sz, r += sz + 1; l < r; l >>= 1, r >>= 1) {
            if (l & 1) res = min(res, t[l++]);
            if (r & 1) res = min(res, t[--r]);
        }
        return res;
    }
};
struct BIT { // 区间加, 单点查
    int n; vector<int> c;
    void init(int n_) { n = n_; c.assign(n + 2, 0); }
    void add(int p, int v) { for (; p <= n; p += p & -p) c[p] += v; }
    void range(int l, int r, int v) { add(l, v); if (r + 1 <= n) add(r + 1, -v); }
    int get(int p) { int s = 0; for (; p > 0; p -= p & -p) s += c[p]; return s; }
};

int main() {
    scanf("%d%d", &n, &q);
    for (int i = 1; i <= n; i++) scanf("%lld%lld", &x[i], &h[i]);
    for (int i = 1; i <= n; i++) {
        if (x[i] - h[i] < x[1]) lp[i] = 0;
        else lp[i] = upper_bound(x + 1, x + n + 1, x[i] - h[i]) - x;
        if (x[i] + h[i] > x[n]) rp[i] = n + 1;
        else rp[i] = lower_bound(x + 1, x + n + 1, x[i] + h[i]) - x - 1;
    }
    { // A[j]
        vector<vector<int>> ex(n + 3);
        for (int p = 1; p <= n; p++) if (rp[p] <= n) ex[rp[p] + 1].push_back(p);
        Seg sg; sg.init(n);
        for (int j = 1; j <= n; j++) {
            for (int p : ex[j]) sg.set(p, INF);
            int res = (lp[j] + 1 <= j) ? lp[j] + 1 : INF;
            int lo = max(lp[j], 1);
            if (lo <= j - 1) res = min(res, sg.qry(lo, j - 1));
            A[j] = res;
            sg.set(j, A[j]);
        }
    }
    { // B[j] (线段树里存 -B)
        vector<vector<int>> ex(n + 3);
        for (int p = 1; p <= n; p++) if (lp[p] >= 1) ex[lp[p] - 1].push_back(p);
        Seg sg; sg.init(n);
        for (int j = n; j >= 1; j--) {
            for (int p : ex[j]) sg.set(p, INF);
            int res = (rp[j] - 1 >= j) ? -(rp[j] - 1) : INF;
            int hi = min(rp[j], n);
            if (j + 1 <= hi) res = min(res, sg.qry(j + 1, hi));
            B[j] = (res == INF) ? -INF : -res;
            sg.set(j, res);
        }
    }
    vector<vector<int>> add(n + 2), qs(n + 2);
    for (int j = 1; j <= n; j++) if (A[j] <= j && B[j] >= j) add[A[j]].push_back(j);
    vector<int> ql(q), qr(q), ans(q);
    for (int i = 0; i < q; i++) { scanf("%d%d", &ql[i], &qr[i]); qs[ql[i]].push_back(i); }
    BIT bit; bit.init(n);
    for (int L = 1; L <= n; L++) {
        int j = L - 1;                       // L 超过 j 后, j 的矩形失效
        if (j >= 1 && A[j] <= j && B[j] >= j) bit.range(j, B[j], -1);
        for (int j2 : add[L]) bit.range(j2, B[j2], +1);
        for (int id : qs[L]) ans[id] = (qr[id] - L + 1) - bit.get(qr[id]);
    }
    for (int i = 0; i < q; i++) printf("%d\n", ans[i]);
}