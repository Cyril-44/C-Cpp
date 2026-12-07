#include <bits/stdc++.h>
#ifndef BVAL
#define BVAL 2048
#endif
#ifndef S1VAL
#define S1VAL 7
#endif
#ifndef S2VAL
#define S2VAL 14
#endif
constexpr int N = 500005, B = BVAL, SH = 10;
typedef int64_t ll;
struct Sum1 {
    ll a[N + (1<<SH)], b[(N>>SH)+1];
    int lmt;
    void update(int p, ll x) { a[p] += x, b[p >> SH] += x; }
    ll sufSum(int p) const {
        ll sum = 0;
        while (p & ((1<<SH)-1)) sum += a[p++];
        for (int i = p >> SH; i <= lmt; i++) sum += b[i];
        return sum;
    }
    void init(int m) { lmt = m >> SH; }
} f1;
constexpr int S1 = S1VAL, S2 = S2VAL;            // 三层：低层块长 2^S1，中层块含 2^(S2-S1) 个低层块
struct Sum2 {
    ll a[N + (1 << S2)][2], mid[(N >> S1) + 2][2], top[(N >> S2) + 2][2];
    bool dirty = false;
    void clear() {
        if (!dirty) return;
        memset(a, 0, sizeof a); memset(mid, 0, sizeof mid); memset(top, 0, sizeof top); dirty = false;
    }
    void updatePre(int p, ll x, int t) {              // 前缀 [0,p] 加
        if (!x) return;
        dirty = true;
        const ll y = x * t;
        for (int i = 0; i < (p >> S2); i++) top[i][0] += x, top[i][1] += y;
        for (int i = (p >> S2) << (S2 - S1); i < (p >> S1); i++) mid[i][0] += x, mid[i][1] += y;
        for (int j = (p >> S1) << S1; j <= p; j++) a[j][0] += x, a[j][1] += y;
    }
    ll at(int p, int t) const {
        const ll *u = a[p], *v = mid[p >> S1], *w = top[p >> S2];
        return (u[0] + v[0] + w[0]) * t - (u[1] + v[1] + w[1]);
    }
} f2;
int opl[N], opr[N], opv[N]; char opo[N];
struct Query { int l, r, id; } que[N];
#ifndef PFD
#define PFD 16
#endif
constexpr int PF = PFD;
int qcnt;
int qs[N + 2], cw[N], lst[N], gpt[N + B + 16];
struct Tag { ll v; int p; } tag[N];
ll ans[N], acc[N];
int main() {
    std::cin.tie(nullptr) -> sync_with_stdio(false);
    int n, m, q; std::cin >> n >> m >> q;
    f1.init(m);
    for (int i = 1; i <= m; i++) {
        int o; std::cin >> o >> opl[i] >> opr[i]; opo[i] = o;
        if (o == 1) std::cin >> opv[i];
    }
    qcnt = q;
    {   // 按 r 计数排序；qs[R] = 第一个 r >= R 的下标
        std::vector<Query> tmp(q);
        for (int i = 0; i < q; i++) std::cin >> tmp[i].l >> tmp[i].r, tmp[i].id = i;
        std::vector<int> cnt(m + 2, 0);
        for (auto &x : tmp) cnt[x.r + 1]++;
        for (int i = 1; i <= m + 1; i++) cnt[i] += cnt[i-1];
        for (int i = 0; i <= m + 1; i++) qs[i] = cnt[i];
        for (auto &x : tmp) que[cnt[x.r]++] = x;
    }
    // ---------- 第 0 遍：全局扫描线（数组代替 map） ----------
    for (int i = 1; i <= m; i++) {
        const int ql = opl[i], qr = opr[i], bl = ql / B, br = qr / B;
        if (opo[i] == 1) {
            const ll bv = 1LL * opv[i] * B;
            for (int b = bl; b <= br; b++) {
                const int ks = B * b, ke = ks + B - 1, sl = std::max(ql, ks), sr = std::min(qr, ke);
                if (sl == ks && sr == ke) tag[b] = {bv, i};
                else {
                    if (tag[b].p) { std::fill(gpt + ks, gpt + ke + 1, tag[b].p); tag[b] = {}; }
                    std::fill(gpt + sl, gpt + sr + 1, i);
                }
            }
        } else {
            for (int b = bl; b <= br; b++) {
                const int ks = B * b, ke = ks + B - 1, sl = std::max(ql, ks), sr = std::min(qr, ke);
                if (sl == ks && sr == ke) { if (tag[b].p) f1.update(tag[b].p, tag[b].v); }
                else if (tag[b].p) f1.update(tag[b].p, 1LL * opv[tag[b].p] * (sr - sl + 1));
                else {
                    int p = sl;
                    while (p <= sr) {
                        const int t = gpt[p]; int e = p;
                        while (e < sr && gpt[e + 1] == t) e++;
                        if (t) f1.update(t, 1LL * opv[t] * (e - p + 1));
                        p = e + 1;
                    }
                }
            }
        }
        for (int j = qs[i]; j < qs[i + 1]; j++) ans[que[j].id] += f1.sufSum(que[j].l);
    }
    // ---------- 每块一遍 ----------
    for (int L = 0; L <= n; L += B) {
        const int R = L + B - 1;
        f2.clear();
        // 1) 无分支预扫描：相交的修改下标列表 + 整块求和的前缀计数（所有状态下都计数）
        int cnt = 0, ws = 0;
        for (int i = 1; i <= m; i++) {
            const bool inter = (opl[i] <= R) & (opr[i] >= L), mod = (opo[i] == 1);
            lst[cnt] = i; cnt += inter & mod;
            ws += (!mod) & (opl[i] <= L) & (opr[i] >= R);
            cw[i] = ws;
        }
        // 2) 事件驱动
        std::map<int, std::tuple<int,int,int>> odt;   // 仅混色时使用：l -> (r, t, v)
        bool same = true; int sameT = 0, sameV = 0;
        int j = 0;
        auto answer = [&](int upto) {                  // 回答所有 r < upto 的询问
            const int e = qs[upto];
            if (f2.dirty) {
                for (; j < e; j++) {
                    if (j + PF < qcnt) __builtin_prefetch(f2.a[que[j + PF].l]);   // (b) 预取 a[L]
                    acc[j] += f2.at(que[j].l, cw[que[j].r]);
                }
            }
            else j = e;
        };
        for (int idx = 0; idx < cnt; idx++) {
            const int i = lst[idx];
            answer(i);
            const int c = cw[i], v = opv[i];
            const int ql = std::max(L, opl[i]), qr = std::min(R, opr[i]);
            const bool whole = (ql == L && qr == R);
            if (same) {
                if (whole) { sameT = i; sameV = v; continue; }
                // 物化：残余段进入 f2
                f2.updatePre(sameT, 1LL * sameV * ((ql - L) + (R - qr)), c);
                odt.clear();
                if (L < ql) odt[L] = {ql - 1, sameT, sameV};
                if (R > qr) odt[qr + 1] = {R, sameT, sameV};
                odt[ql] = {qr, i, v};
                f2.updatePre(i, 1LL * v * (qr - ql + 1), c);
                same = false;
            } else {
                auto it = --odt.upper_bound(ql);
                auto l = it->first; auto [r, t1, v1] = it->second;
                if (l <= ql && r >= qr) {
                    f2.updatePre(t1, -1LL * v1 * (qr - ql + 1), c);
                    it = odt.erase(it);
                    if (l < ql) odt[l] = {ql - 1, t1, v1};
                    if (r > qr) odt[qr + 1] = {r, t1, v1};
                } else {
                    auto it2 = --odt.upper_bound(qr);
                    auto l2 = it2->first; auto [r2, t2, v2] = it2->second;
                    f2.updatePre(t1, -1LL * v1 * (r - ql + 1), c);
                    f2.updatePre(t2, -1LL * v2 * (qr - l2 + 1), c);
                    odt.erase(it2), it = odt.erase(it);
                    if (l < ql) odt[l] = {ql - 1, t1, v1};
                    if (r2 > qr) odt[qr + 1] = {r2, t2, v2};
                    for (; it != odt.end(); it = odt.erase(it)) {
                        auto ll = it->first;
                        if (ll > qr) break;
                        auto [rr, tt, vv] = it->second;
                        f2.updatePre(tt, -1LL * vv * (rr - ll + 1), c);
                    }
                }
                if (whole) { odt.clear(); same = true; sameT = i; sameV = v; }
                else { odt[ql] = {qr, i, v}; f2.updatePre(i, 1LL * v * (qr - ql + 1), c); }
            }
        }
        answer(m + 1);
    }
    for (int j = 0; j < q; j++) ans[que[j].id] += acc[j];
    for (int i = 0; i < q; i++) std::cout << ans[i] << '\n';
}