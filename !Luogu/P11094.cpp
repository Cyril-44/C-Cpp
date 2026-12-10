#include <bits/stdc++.h>
constexpr int N = 500005;
int x[N], h[N];
int lp[N], rp[N];
int l[N], r[N];
int n;
struct BIT1 {
    int tr[N];
    void clear() { memset(tr, 0, sizeof tr); }
    void upd(int p, int x) { for (; p <= n; p += p & -p) tr[p] = std::max(tr[p], x); }
    int inq(int p) { int res = 0; for (; p > 0; p -= p & -p) res = std::max(res, tr[p]); return res; }
} f1;
struct SegTr {
    
} f2;
int main() {
    int q;
    scanf("%d%d", &n, &q);
    for (int i = 1; i <= n; i++) scanf("%d%d", &x[i], &h[i]);
    for (int i = 1; i <= n; i++) {
        lp[i] = std::upper_bound(x+1, x+1+n, x[i] - h[i]) - x;
        rp[i] = std::lower_bound(x+1, x+1+n, x[i] + h[i]) - x - 1;
    }
    for (int i = 1; i <= n; i++) {
        if (lp[i] == i || rp[i] == i)
            l[i] = f1.inq(n - (i + 1) + 1) + 1;
        f1.upd(n - rp[i] + 1, i);
    }
    f1.clear();
    for (int i = n; i >= 1; i--) {
        if (lp[i] == i || rp[i] == i)
            r[i] = n - f1.inq(i - 1) + 1 - 1;
        f1.upd(rp[i], n - i + 1);
    }

}