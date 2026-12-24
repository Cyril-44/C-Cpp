#include <bits/stdc++.h>
using namespace std;
typedef pair<int, int> p;
const int maxn = 1 << 20;
char in[maxn], out[maxn], *p1 = in, *p2 = in, *p3 = out;
#define getchar() (p1 == p2 && (p2 = (p1 = in) + fread(in, 1, maxn, stdin), p1 == p2) ? EOF : *p1++)
#define flush() (fwrite(out, 1, p3 - out, stdout))
#define putchar(x) (p3 == out + maxn && (flush(), p3 = out), *p3++ = (x))
template <typename type> void read(type &x) {
    x = 0;
    int f = 1;
    char c = getchar();
    while (c < 48 || c > 57) {
        if (c == '-') f = -1;
        c = getchar();
    }
    while (c >= 48 && c <= 57) x = x * 10 + c - 48, c = getchar();
    x *= f;
}
template <typename type, typename... T> void read(type &x, T &...y) {
    read(x), read(y...);
}
template <typename type> inline void write(type x, bool mode = 1) { // 0为空格，1为换行
    x < 0 ? x = -x, putchar('-') : 0;
    static short Stack[50], top(0);
    do Stack[++top] = x % 10, x /= 10;
    while (x);
    while (top) putchar(Stack[top--] | 48);
    mode ? putchar('\n') : putchar(' ');
}
int n, m, a[1000005], st[1000005], top, w1[1000005], w4[1000005];
int mxl1[1000005], mxl2[1000005], f[1000005][20], ans;
vector<int> q[1000005];
vector<p> q2[1000005];
struct segtree {
    int mx[4000005];
    void push_up(int x) { mx[x] = max(mx[x << 1], mx[x << 1 | 1]); }
    void update(int x, int l, int r, int w, int k) {
        if (l == r) {
            mx[x] = k;
            return;
        }
        int mid = l + r >> 1;
        if (mid >= w)
            update(x << 1, l, mid, w, k);
        else
            update(x << 1 | 1, mid + 1, r, w, k);
        push_up(x);
    }
    int query(int x, int l, int r, int L, int R) {
        if (l >= L && r <= R) return mx[x];
        int mid = l + r >> 1, cnt = 0;
        if (mid >= L) cnt = query(x << 1, l, mid, L, R);
        if (mid < R) cnt = max(cnt, query(x << 1 | 1, mid + 1, r, L, R));
        return cnt;
    }
} seg;
void work(int *mxl) {
    for (int i = 1; i <= n; i++) {
        while (top && a[st[top]] > a[i]) top--;
        if (top) {
            w1[i] = st[top];
            q[st[top]].push_back(i);
        }
        st[++top] = i;
    }
    memset(seg.mx, 0, sizeof(seg.mx));
    for (int i = 1; i <= n; i++) {
        for (int x : q[i]) { w4[x] = seg.query(1, 1, n, a[x], n); }
        seg.update(1, 1, n, a[i], i);
    }
    for (int i = 1; i <= n; i++) {
        if (w1[i] && w4[i]) { q2[w4[i]].push_back({w1[i], i}); }
    }
    memset(seg.mx, 0, sizeof(seg.mx));
    for (int i = 1; i <= n; i++) {
        for (auto x : q2[i]) { mxl[x.second] = seg.query(1, 1, n, a[x.first], a[x.second]); }
        seg.update(1, 1, n, a[i], i);
    }
}
int main() {
    read(n, m);
    for (int i = 1; i <= n; i++) { read(a[i]); }
    work(mxl1);
    top = 0;
    memset(w1, 0, sizeof(w1));
    memset(w4, 0, sizeof(w4));
    for (int i = 1; i <= n; i++) {
        q[i].clear(), q2[i].clear();
        a[i] = n - a[i] + 1;
    }
    work(mxl2);
    for (int i = 1; i <= n; i++) { f[i][0] = max({f[i - 1][0], mxl1[i], mxl2[i]}); }
    for (int j = 1; j < 20; j++) {
        for (int i = 1; i <= n; i++) { f[i][j] = f[f[i][j - 1]][j - 1]; }
    }
    while (m--) {
        int l, r;
        read(l, r);
        ans = r - l;
        for (int i = 19; i >= 0; i--) {
            if (f[r][i] >= l) {
                r = f[r][i];
                ans -= 1 << i;
            }
        }
        write(ans);
    }
    flush();
    return 0;
}