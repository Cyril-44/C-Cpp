#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

constexpr int SH = 9;          // L 轴（时间轴）分块的位移
int n, m, q, B;                // B: 序列分块长度

struct Op { int o, l, r, v; };
vector<Op> op;
vector<int> opv;               // opv[t] = 第 t 个修改的 v，opv[0]=0

// ---------- 全局扫描线用：单点加 O(1) / 后缀和 O(sqrt m) ----------
struct SufD {
    vector<ll> a, b; int nb;
    void init(int M) { nb = (M >> SH) + 1; a.assign((size_t)nb << SH, 0); b.assign(nb, 0); }
    void add(int p, ll x) { a[p] += x; b[p >> SH] += x; }
    ll suf(int p) {
        ll s = 0; int k = p >> SH, e = (k + 1) << SH;
        for (int i = p; i < e; i++) s += a[i];
        for (int j = k + 1; j < nb; j++) s += b[j];
        return s;
    }
} D;

// ---------- 每块那一遍用：前缀加 O(sqrt m) / 单点查 O(1) ----------
struct Pair { ll a, b; };      // a: S1(sum w), b: S2(sum w*c(a))，放一起一次访存
struct PreS {
    vector<Pair> val, tag; int nb;
    void init(int M) { nb = (M >> SH) + 1; val.assign((size_t)nb << SH, {0, 0}); tag.assign(nb, {0, 0}); }
    void clear() {
        memset(val.data(), 0, val.size() * sizeof(Pair));
        memset(tag.data(), 0, tag.size() * sizeof(Pair));
    }
    void addPre(int t, ll x1, ll x2) {   // [0,t] 加
        int k = t >> SH;
        for (int i = 0; i < k; i++) tag[i].a += x1, tag[i].b += x2;
        for (int i = k << SH; i <= t; i++) val[i].a += x1, val[i].b += x2;
    }
    ll query(int L, ll c) const {
        const Pair &u = val[L], &w = tag[L >> SH];
        return c * (u.a + w.a) - (u.b + w.b);
    }
} S;

int main(int argc, char **argv) {
    scanf("%d %d %d", &n, &m, &q);
    op.resize(m + 1); opv.assign(m + 1, 0);
    for (int i = 1; i <= m; i++) {
        scanf("%d %d %d", &op[i].o, &op[i].l, &op[i].r);
        if (op[i].o == 1) scanf("%d", &op[i].v), opv[i] = op[i].v;
    }
    vector<int> ql_(q), qr_(q);
    vector<int> qs(m + 2, 0);
    for (int i = 0; i < q; i++) scanf("%d %d", &ql_[i], &qr_[i]), qs[qr_[i] + 1]++;
    for (int i = 1; i <= m + 1; i++) qs[i] += qs[i - 1];     // qs[R]..qs[R+1]-1 是 R 的询问
    vector<int> qL(q), qid(q), fill_(qs.begin(), qs.end());
    for (int i = 0; i < q; i++) { int p = fill_[qr_[i]]++; qL[p] = ql_[i]; qid[p] = i; }
    vector<ll> ans(q, 0);

    B = max(1, (int)(2.8 * sqrt((double)n)));
    if (argc > 1) B = atoi(argv[1]);
    int nbk = (n + B - 1) / B;
    D.init(m); S.init(m);

    // ================= 第 0 遍：全局扫描线，只处理 "散块求和" 与 "整块同值的求和" =================
    {
        vector<int> gpt(n + 1, 0), bt(nbk, 0);
        vector<char> same(nbk, 1);
        for (int i = 1; i <= m; i++) {
            const Op &o = op[i];
            int kl = (o.l - 1) / B, kr = (o.r - 1) / B;
            for (int k = kl; k <= kr; k++) {
                int bl = k * B + 1, br = min(n, bl + B - 1);
                int ql = max(o.l, bl), qr = min(o.r, br);
                bool whole = (ql == bl && qr == br);
                if (o.o == 1) {
                    if (whole) { same[k] = 1; bt[k] = i; }
                    else {
                        if (same[k]) { for (int p = bl; p <= br; p++) gpt[p] = bt[k]; same[k] = 0; }
                        for (int p = ql; p <= qr; p++) gpt[p] = i;
                    }
                } else {
                    if (same[k]) {
                        int t = bt[k];
                        if (t) D.add(t, (ll)(qr - ql + 1) * opv[t]);
                    } else if (!whole) {
                        int p = ql;
                        while (p <= qr) {                      // 相同 t 的连续段合并成一次修改
                            int t = gpt[p], e = p;
                            while (e < qr && gpt[e + 1] == t) e++;
                            if (t) D.add(t, (ll)(e - p + 1) * opv[t]);
                            p = e + 1;
                        }
                    }
                    // whole && !same：留给第 b 遍
                }
            }
            for (int j = qs[i]; j < qs[i + 1]; j++) ans[qid[j]] += D.suf(qL[j]);
        }
    }

    // ================= 第 1..nbk 遍：每块单独扫，处理 "整块求和 × 块内多段" =================
    vector<int> lpt(B);
    for (int k = 0; k < nbk; k++) {
        int bl = k * B + 1, br = min(n, bl + B - 1), len = br - bl + 1;
        bool same = true, dirty = false;
        int bt = 0; ll c = 0;
        auto ins = [&](int t, int l) {
            if (!t) return;
            ll w = (ll)opv[t] * l; S.addPre(t, w, w * c); dirty = true;
        };
        auto del = [&](int t, int l) {
            if (!t) return;
            ll w = (ll)opv[t] * l; S.addPre(t, -w, -w * c); dirty = true;
        };
        auto delRange = [&](int x, int y) {   // 块内下标 [x,y]，相同 t 合并
            int p = x;
            while (p <= y) {
                int t = lpt[p], e = p;
                while (e < y && lpt[e + 1] == t) e++;
                del(t, e - p + 1);
                p = e + 1;
            }
        };
        for (int i = 1; i <= m; i++) {
            const Op &o = op[i];
            int ql = max(o.l, bl), qr = min(o.r, br);
            if (ql <= qr) {
                bool whole = (ql == bl && qr == br);
                if (o.o == 2) { if (whole) c++; }
                else if (whole) {
                    if (!same) { delRange(0, len - 1); same = true; }
                    bt = i;
                } else {
                    if (same) { for (int p = 0; p < len; p++) lpt[p] = bt; ins(bt, len); same = false; }
                    delRange(ql - bl, qr - bl);
                    for (int p = ql - bl; p <= qr - bl; p++) lpt[p] = i;
                    ins(i, qr - ql + 1);
                }
            }
            if (dirty) for (int j = qs[i]; j < qs[i + 1]; j++) ans[qid[j]] += S.query(qL[j], c);
        }
        if (dirty) S.clear();
    }

    for (int i = 0; i < q; i++) printf("%lld\n", ans[i]);
}

/*
先把你的判断核对一下，再把代码改成能跑的版本。我会写出来并和暴力对拍。

样例过了（64 0 0 36）。下面用不同的块长做随机对拍，小块长会让块边界和各种状态都出现。

1500 组随机数据、5 种块长都一致。再测一下最大规模的速度。

现在 6 秒左右，卡在限时边缘。我先看时间花在哪个阶段。

每块那一遍占了几乎全部时间，而第 0 遍只要 0.4 秒。这说明块长取偏小了，可以把重心往第 0 遍挪，试几个 B：

B 取 1500～2000 在各组数据上最均衡。我把默认值改成约 $2.8\sqrt n$，再用默认块长跑一遍中等规模对拍，然后给你最终版本。

你的判断是对的：`f1` 在你这个结构里确实做不了。我把代码拆成两遍重写了一版，名为 `P10081.cpp`，已和暴力对拍通过（块长 1～7 的 1500 组小数据，加默认块长下 60 组中等数据）。$n=m=q=5\times10^5$ 时本机 2.3～3.6 秒。

## 一、问题出在哪

你把"散块求和"写进了**每个块各扫一遍**的循环里，于是 `f1` 同时承担了两件事：

- 它是 $L$ 轴上"单点加、后缀查"的结构，修改多、查询少，这对应的是全局扫描线。
- 但放在 $n/B$ 遍循环里，每遍都要对全部 $q$ 个询问读一次 `f1.sufSum`。这是 $q\cdot n/B$ 次 $O(\sqrt m)$ 的读取，复杂度爆掉。

`f1` 必须只存在于**一遍全局的 $R$ 扫描**里，询问只读一次。块内那一遍则完全不碰 `f1`，只读 `f2`、`f3`（$O(1)$ 查询）。

## 二、拆成两遍

| | 全局扫描线（第 0 遍） | 每块一遍（第 $b$ 遍） |
|---|---|---|
| 状态 | 每位置 `pt[p]`，每块 `bt`、`same` | 块内 `lpt[]`、`bt`、`same`、计数 `c` |
| 求和的散块部分 | 逐位置 `D.add(pt, v)`（相同 `pt` 的连续段合并） | 不处理 |
| 整块且 `same` | `D.add(bt, len*bv)` | `c++`（无存活段，不影响结果） |
| 整块且不 `same` | 不处理 | `c++`，贡献由存活段承担 |
| 询问 | `ans += D.suf(L)` | `ans += c*S1[L]-S2[L]` |

## 三、你的代码里需要改的几处

1. **必须有 `same` 状态。** 你的 ODT 始终保存着段，整块覆盖时又插入一个新段。这样每个"操作 × 块"对都可能产生事件，总数是 $O(m\cdot n/B)$，每个事件还要 $O(\sqrt m)$。整块覆盖只应该在块"不同值"时清掉所有段，然后进入 `same`，不插入新段，之后由 `D` 负责。
2. **删除事件不要写进 `f1`。** 删除时让 $S_1$ 减 $w$，$S_2$ 减 $w\cdot c(\text{now})$，已删除段的贡献就留在 $S_2$ 里冻结了：$-S_2$ 剩下 $w\,(c(d)-c(a))$。这样 `f1` 就完全不用接收块内事件。
3. **整块判断写错了。** `if (ql == qr) ++c[i]` 判的是"只有一个位置"，应该是 `ql == bl && qr == br`。
4. **插入权值用了过期变量。** 插入后写的 `(r - l + 1ll)` 用的是循环里残留的 `l, r`，应该是 `qr - ql + 1`。
5. **`updatePre` 里 `i` 永远是 1。** `for (int i = 1; j <= p; j += B) b[i] += x;` 没有 `i++`。
6. **删除时不需要 $c(a)$。** 因为权值按长度线性，删除只用当前的 $c$。所以块内每个位置只需存一个时间 `lpt[p]`，值用 `opv[lpt[p]]` 查，不用 `map`，用数组暴力即可：每次散块修改 $O(B)$，整块覆盖只在块不 `same` 时才扫一次，这一步被前面的散块修改摊销，总共 $O(mB)$。

## 四、关键代码

两遍的骨架如下，完整版见 `P10081.cpp`：

```cpp
// 第 0 遍：全局扫描线
for (int i = 1; i <= m; i++) {
    for (块 k 与 [l,r] 相交) {
        if (修改) {
            if (整块) same[k]=1, bt[k]=i;
            else { if (same[k]) 下传 bt[k] 到每个位置, same[k]=0; 区间赋 i; }
        } else {                                  // 求和
            if (same[k]) D.add(bt[k], 长度 * opv[bt[k]]);
            else if (!整块) 逐位置（相同 pt 合并）D.add(pt, v);
        }
    }
    for (时刻 i 的询问) ans += D.suf(L);
}

// 第 b 遍：每块单独扫
for (块 k) {
    same = true; c = 0;
    for (int i = 1; i <= m; i++) {
        if (整块求和) c++;
        else if (整块覆盖) { if (!same) 删光所有段, same = true; bt = i; }
        else if (散块覆盖) {
            if (same) 物化为一段 (bt) 并插入事件, same = false;
            删 [ql,qr] 内的段; 赋 lpt = i; 插入新段;
        }
        for (时刻 i 的询问) ans += c * S1[L] - S2[L];
    }
}
```

## 五、性能

块长太小时会慢，因为每块要完整扫 $m$ 个操作和 $q$ 个询问，共 $n/B$ 遍。我测的结果如下：

| $B$ | rand | adv（单点修改加 `[2,n-1]` 求和） |
|---|---|---|
| 700 | 6.3 s | 4.6 s |
| 1500 | 4.0 s | 2.9 s |
| 2000 | 3.6 s | 3.0 s |
| 3000 | 3.5 s | 3.0 s |

默认取 $B\approx2.8\sqrt n$（$n=5\times10^5$ 时约 2000）。想再压时间，把询问读取留在 $S_1,S_2$ 合并的一次访存里已经做了，剩下的瓶颈主要是每遍扫描和读取 $q\cdot n/B$ 次。这些都是我在自己机器上测的，评测机的实际速度可能不同。
*/