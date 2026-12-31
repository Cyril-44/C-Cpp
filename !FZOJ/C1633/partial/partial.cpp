#include <bits/stdc++.h>
constexpr int N = 200005;
#ifdef CLANGD
# define N 25
#endif
std::vector<int> g[N];
char s[N];
inline int toid(char ch) {
    if (ch == '?') return 2;
    return ch - '0';
}
int n;
template<class T>
struct BIT {
    T tr[N];
    void upd(int p, T x) { for (; p <= n; p += p & -p) tr[p] += x; }
    T sum(int p) const { T res = 0; for (; p > 0; p -= p & -p) res += tr[p]; return res; }
    T ssum(int p) const { return sum(n) - sum(p); }
};
class SegTr {
#define mid ((l+r)>>1)
    struct Node {
        int64_t sum;
        int cnt, add;
        void pull(int x) {
            sum += 1LL * x * cnt;
            add += x;
        }
    } tr[N << 2];
    int L, R, X, Y;
    void pushdown(int u) {
        if (tr[u].add) {
            tr[u<<1].pull(tr[u].add);
            tr[u<<1|1].pull(tr[u].add);
            tr[u].add = 0;
        }
    }
    void pushup(int u) {
        tr[u].sum = tr[u<<1].sum + tr[u<<1|1].sum;
        tr[u].cnt = tr[u<<1].cnt + tr[u<<1|1].cnt;
    }
    void upd(int u, int l, int r) {
        if (L <= l && r <= R) return tr[u].pull(X);
        pushdown(u);
        if (L <= mid) upd(u<<1, l, mid);
        if (mid < R) upd(u<<1|1, mid+1, r);
        pushup(u);
    }
    void upd2(int u, int l, int r) {
        if (l == r) { tr[u].sum = X, tr[u].cnt = Y; return; }
        pushdown(u);
        L <= mid ? upd2(u<<1, l, mid) : upd2(u<<1|1, mid+1, r);
        pushup(u);
    }
    int64_t inq(int u, int l, int r) {
        if (L <= l && r <= R) return tr[u].sum;
        pushdown(u); int64_t res = 0;
        if (L <= mid) res += inq(u<<1, l, mid);
        if (mid < R) res += inq(u<<1|1, mid+1, r);
        return res;
    }
public:
    void update(int l, int r, int x) { L=l, R=r, X=x; upd(1, 1, n); }
    void change(int p, int x, int y) { L=p, X=x, Y=y; upd2(1, 1, n); }
    int64_t sum(int l, int r) { L=l, R=r; return inq(1, 1, n); }
};
int main() {
    int q;
    scanf("%d%d %s", &n, &q, s+1);
    bool star = true, chain = true;
    for (int i = 2; i <= n; i++) {
        int fa; scanf("%d", &fa);
        g[fa].push_back(i);
        star &= fa == 1;
        chain &= fa == i-1;
    }
    if (star) {
        int cnt[3][3]{};
        for (int i = 2; i <= n; i++)
            cnt[toid(s[1])][toid(s[i])]++;
        auto calc = [&]() {
            return cnt[2][1] + cnt[0][1] + cnt[2][2] + cnt[0][2];
        };
        while (q--) {
            int u; char c; scanf("%d %c", &u, &c);
            if (u == 1) {
                if (s[1] != c) {
                    cnt[toid(c)][0] += cnt[toid(s[1])][0];
                    cnt[toid(c)][1] += cnt[toid(s[1])][1];
                    cnt[toid(c)][2] += cnt[toid(s[1])][2];
                    cnt[toid(s[1])][0] = 0;
                    cnt[toid(s[1])][1] = 0;
                    cnt[toid(s[1])][2] = 0;
                    s[1] = c;
                }
            } else {
                cnt[toid(s[1])][toid(s[u])]--;
                cnt[toid(s[1])][toid(s[u] = c)]++;
            }
            printf("%d\n", calc());
        }
    } else if (chain) {
        static BIT<int> ffen[3];
        static SegTr fseg[4];
        int64_t base = 0;
        for (int i = 1; i <= n; i++) ffen[toid(s[i])].upd(i, 1);
        for (int i = 1; i <= n; i++)
            if (s[i] == '0') {
                fseg[0].change(i, 0, 1);
            } else if (s[i] == '1') {
                base += ffen[0].sum(i);
                fseg[1].change(i, 0, 1);
            } else if (s[i] == '?') {
                fseg[2].change(i, 0, 1);
                fseg[3].change(i, 0, 1);
            }
        for (int i = 1; i <= n; i++)
            if (s[i] == '0') {
                fseg[2].update(i, n, 1);
            } else if (s[i] == '1') {
                fseg[3].update(1, i, 1);
            } else {
                fseg[0].update(1, i, 1);
                fseg[1].update(i, n, 1);
            }
        auto calc = [&]() {
            auto at = [](int p) { return fseg[0].sum(1, p) + fseg[1].sum(p+1, n) + ffen[2].sum(p) * ffen[2].ssum(p) + fseg[3].sum(1, p) + fseg[2].sum(p+1, n); };
            int l = 1, r = n;
            while (r-l >= 3) {
                int ml = l + (r-l)/3, mr = l + (r-l)*2/3;
                if (at(ml) < at(mr)) l = ml;
                else r = mr;
            }
            int64_t res = 0;
            for (int i = l; i <= r; i++) res = std::max(res, at(i));
            return base + res;
        };
        auto apply = [&](int i, int flg) {
            ffen[toid(s[i])].upd(i, flg);
            if (s[i] == '0') {
                base = flg * ffen[1].ssum(i);
                if (flg == 1) fseg[0].change(i, ffen[2].ssum(i), 1);
                else fseg[0].change(i, 0, 0);
                fseg[2].update(i, n, flg);
            }
            else if (s[i] == '1') {
                base += flg * ffen[0].sum(i);
                if (flg == 1) fseg[1].change(i, ffen[2].sum(i), 1);
                else fseg[1].change(i, 0, 0);
                fseg[3].update(1, i, flg);
            }
            else {
                fseg[0].update(1, i, flg);
                fseg[1].update(i, n, flg);
                if (flg == 1) fseg[2].change(i, ffen[0].sum(i), 1), fseg[3].change(i, ffen[1].ssum(i), 1);
                else fseg[2].change(i, 0, 0), fseg[3].change(i, 0, 0);
            }
        };
        while (q--) {
            int u; char c; scanf("%d %c", &u, &c);
            apply(u, -1); s[u] = c; apply(u, 1);
            printf("%lld\n", calc());
        }
    }
}