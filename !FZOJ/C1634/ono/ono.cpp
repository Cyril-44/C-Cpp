#include <bits/stdc++.h>
namespace LP {
constexpr int N = 20*20+1, M = 20+20+1;
constexpr double INF = 1e200;
int n, m;
double a[M][N], b[M], c[N], v;
void pivot(int l, int e) { // 转轴操作函数
    b[l] /= a[l][e];
    for (int j = 1; j <= n; j++)
        if (j != e) a[l][j] /= a[l][e];
    a[l][e] = 1 / a[l][e];
    for (int i = 1; i <= m; i++)
        if (i != l && fabs(a[i][e]) > 0) {
            b[i] -= a[i][e] * b[l];
            for (int j = 1; j <= n; j++)
                if (j != e) a[i][j] -= a[i][e] * a[l][j];
            a[i][e] = -a[i][e] * a[l][e];
        }
    v += c[e] * b[l];
    for (int j = 1; j <= n; j++)
        if (j != e) c[j] -= c[e] * a[l][j];
    c[e] = -c[e] * a[l][e];
}
double simplex(int _n, int _m) {
    n = _n, m = _m;
    while (true) {
        int e = 0, l = 0;
        for (e = 1; e <= n; e++)
            if (c[e] > (double)0) break;
        if (e == n + 1) return v; // 此时v即为最优解
        double mn = INF;
        for (int i = 1; i <= m; i++) {
            if (a[i][e] > (double)0 && mn > b[i] / a[i][e]) {
                mn = b[i] / a[i][e]; // 找对这个e限制最紧的l
                l = i;
            }
        }
        if (mn == INF) return INF; // unbounded
        pivot(l, e);
    }
}
}

constexpr int N = 100005;
int AS[N];
int64_t sa[N], ans[N];
struct Prob {
    int l, r, b;
} B[N];
int main() {
    int n, m;
    scanf("%d%d", &n, &m);
    bool ai0 = true, bi0 = true, lord = true, li1 = true;
    for (int i = 1; i <= n; i++) {
        scanf("%d", &AS[i]);
        if (AS[i]) ai0 = false;
    }
    for (int i = 1; i <= m; i++) {
        scanf("%d%d%d", &B[i].l, &B[i].r, &B[i].b);
        if (B[i].b) bi0 = false;
        if (B[i].l <= B[i-1].r) lord = false;
        if (B[i].l != 1) li1 = false;
    }
    if (ai0 || bi0) {
        for (int i = 1; i <= n; i++) printf("0%c", " \n"[i==n]);
    } else if (lord) {
        for (int i = 1; i <= n; i++) sa[i] = sa[i-1] + AS[i];
        for (int i = 1; i <= m; i++) {
            B[i].b = std::min((int64_t)B[i].b, sa[B[i].r] - sa[B[i].l-1]);
            for (int j = B[i].l; j <= B[i].r; j++)
                ans[j] = B[i].b;
        }
        for (int i = 1; i <= n; i++) printf("%ld%c", ans[i], " \n"[i==n]);
    } else if (li1) {
        int64_t now = 0, left = 0;
        std::sort(B+1, B+1+n, [](const Prob& x, const Prob& y) { return x.r > y.r; });
        for (int i = n, j = 1; i >= 1; i--) {
            for (; j <= m && B[j].r == i; j++) left += B[j].b;
            if (AS[i] > left) now += left, left = 0;
            else now += AS[i], left -= AS[i];
            ans[i] = now;
        }
        for (int i = 1; i <= n; i++) printf("%ld%c", ans[i], " \n"[i==n]);
    } else if (n <= 20 && m <= 20) {
        
    }
}
