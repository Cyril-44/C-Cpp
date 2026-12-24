#include <bits/stdc++.h>
constexpr int N = 1000005, K = 19;
#ifdef CLANGD
#define N 15
#endif
int a[N], pre[N][K+1], n;

namespace FastI {
    char buf[1 << 20], *p1=nullptr, *p2=nullptr;
    inline char get() {
        if (p1 == p2) p2 = (p1=buf) + fread(buf, 1, sizeof buf, stdin);
        return *p1++;
    }
    inline void in(int &x) {
        char ch = get();
        while (ch < '0' || ch > '9') ch = get();
        for (x = ch ^ '0', ch = get(); ch >= '0' && ch <= '9'; ch = get())
            x = (x << 3) + (x << 1) + (ch ^ '0');
    }
} using FastI::in;

struct FastO {
    char buf[1 << 20], *p1=buf;
    const char *p2 = buf + sizeof(buf);
    inline void flush() { fwrite(buf, p1-buf, 1, stdout), p1=buf; }
    inline void pc(char c) {
        if (p1 == p2) fwrite(buf, sizeof buf, 1, stdout), p1=buf;
        *p1++ = c;
    }
    template<class T> inline void operator()(T x, char end='\n') {
        int8_t sta[64];
        sta[sta[0] = 1] = x % 10;
        while (x /= 10) sta[++sta[0]] = x % 10;
        while (sta[0]) pc(sta[sta[0]--] | '0');
        if (end) pc(end);
    }
    inline void puts(const char *s) {
        for (int i = 0; s[i]; i++) pc(s[i]);
        pc('\n');
    }
    ~FastO() { flush(); }
} out;

class SegTr {
    constexpr static int M = 1 << 20;
    int mx[M << 1];
    void pushup(int u) { mx[u] = std::max(mx[u<<1], mx[u<<1|1]); }
public:
    void clear() { memset(mx, 0, sizeof mx); }
    void set(int p) {
        int u = a[p] + M;
        mx[u] = p;
        while (u >>= 1) pushup(u);
    }
    int inquireMx(int l, int r) {
        int res = 0;
        for (l += M-1, r += M+1; l ^ r ^ 1; l >>= 1, r >>= 1) {
            if (l&1^1) res = std::max(res, mx[l^1]);
            if (r&1) res = std::max(res, mx[r^1]);
        }
        return res;
    }
} f;
std::vector<int> v1[N];
std::vector<std::pair<int,int>> v4[N];
void work() {
    static int sta[N], p1[N], p4[N];
    memset(p1, 0, sizeof p1);
    memset(p4, 0, sizeof p4);
    int top = 0;
    for (int i = 1; i <= n; i++) v1[i].clear(), v4[i].clear();
    for (int i = 1; i <= n; i++) { // i = p3
        while (top && a[sta[top]] > a[i]) --top;
        p1[i] = sta[top], v1[p1[i]].push_back(i), sta[++top] = i;
    }
    f.clear();
    for (int i = 1; i <= n; i++) { // i = p1
        for (int j : v1[i]) p4[j] = f.inquireMx(a[j], n);
        f.set(i);
    }
    for (int i = 1; i <= n; i++) // i = p3
        if (p1[i] && p4[i]) v4[p4[i]].emplace_back(p1[i], i);
    f.clear();
    for (int i = 1; i <= n; i++) { // i = p4
        for (auto [j, k] : v4[i]) pre[k][0] = std::max(pre[k][0], f.inquireMx(a[j], a[k]));
        f.set(i);
    }
}
int main() {
    int q; in(n), in(q);
    for (int i = 1; i <= n; i++) in(a[i]);
    work();
    for (int i = 1; i <= n; i++) a[i] = n - a[i] + 1;
    work();
    for (int i = 1; i <= n; i++) pre[i][0] = std::max(pre[i][0], pre[i-1][0]);
    for (int k = 1; k <= K; k++) for (int i = 1; i <= n; i++) pre[i][k] = pre[pre[i][k-1]][k-1];
    while (q--) {
        int l, r; in(l), in(r);
        int ans = r - l;
        for (int k = K; k >= 0; k--)
            if (pre[r][k] >= l) r = pre[r][k], ans -= 1<<k;
        out(ans);
    }
}