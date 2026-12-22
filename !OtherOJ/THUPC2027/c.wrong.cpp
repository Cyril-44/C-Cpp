#include <bits/stdc++.h>
constexpr int N = 100005;

#define pdbg(...) fprintf(stderr, __VA_ARGS__)

using LL = long long;
constexpr LL INF = 1ll << 61;
struct Dog {
    LL c, t;
    bool operator<(const Dog &o) const { return t < o.t || (t == o.t && c < o.c); }
    bool operator>(const Dog &o) const { return o < *this; }
    bool operator>=(const Dog &o) const { return o <= *this; }
    bool operator==(const Dog &o) const { return t == o.t && c == o.c; }
    bool operator<=(const Dog &o) const { return t < o.t || (t == o.t && c <= o.c); }
} a[N], mp[N];
static std::mt19937 rng(std::random_device{}());
struct Treap {
    struct Node {
        Dog o, mn, mx;
        int ls, rs, sz;
        LL add, v, mxv;
        unsigned w;
        Node() : w(rng()) {}
        void pull(LL t) { v += t, add += t, mxv += t; }
    } tr[N];
    void pushup(int u) {
        tr[u].mn = tr[u].ls ? tr[tr[u].ls].mn : tr[u].o;
        tr[u].mx = tr[u].rs ? tr[tr[u].rs].mx : tr[u].o;
        tr[u].mxv = tr[u].v;
        tr[u].sz = (tr[u].ls ? tr[tr[u].ls].sz : 0) + 1 + (tr[u].rs ? tr[tr[u].rs].sz : 0);
        if (tr[u].ls) tr[u].mxv = std::max(tr[u].mxv, tr[tr[u].ls].mxv);
        if (tr[u].rs) tr[u].mxv = std::max(tr[u].mxv, tr[tr[u].rs].mxv);
    }
    void pushdown(int u) {
        if (tr[u].add) {
            if (tr[u].ls) tr[tr[u].ls].pull(tr[u].add);
            if (tr[u].rs) tr[tr[u].rs].pull(tr[u].add);
            tr[u].add = 0;
        }
    }
    int merge(int u, int v) {
        if (!u || !v) return u | v;
        if (tr[u].w < tr[v].w) {
            pushdown(u);
            tr[u].rs = merge(tr[u].rs, v);
            pushup(u);
            return u;
        }
        pushdown(v);
        tr[v].ls = merge(u, tr[v].ls);
        pushup(v);
        return v;
    }
    Dog targ;
    std::tuple<int,int,int> split(int u) {
        if (!u) return {0, 0, 0};
        int ls = tr[u].ls, rs = tr[u].rs;
        if (tr[u].o == targ) {
            pushdown(u);
            tr[u].ls = tr[u].rs = 0;
            pushup(u);
            return {ls, u, rs};
        }
        if (tr[u].o > targ) {
            pushdown(u);
            tr[u].ls = 0;
            pushup(u);
            auto [l, m, r] = split(ls);
            return {l, m, merge(r, u)};
        }
        pushdown(u);
        tr[u].rs = 0;
        pushup(u);
        auto [l, m, r] = split(rs);
        return {merge(u, l), m, r};
    }
    std::pair<int,int> lowerbound(int u) {
        if (!u) return {0, 0};
        int ls = tr[u].ls, rs = tr[u].rs;
        if (tr[u].o >= targ) {
            pushdown(u);
            tr[u].ls = 0;
            pushup(u);
            auto [l, r] = lowerbound(ls);
            return {l, merge(r, u)};
        }
        pushdown(u);
        tr[u].rs = 0;
        pushup(u);
        auto [l, r] = lowerbound(rs);
        return {merge(u, l), r};
    }
    int tot;
    int build(int l, int r) {
        if (l > r) return 0;
        int m = (l + r) >> 1;
        int u = ++tot;
        tr[u].o = a[m];
        tr[u].v = a[m].c - (m-1);
        tr[u].ls = build(l, m-1);
        tr[u].rs = build(m+1, r);
        pushup(u);
        return u;
    }
    void reinit(int u, int rk) {
        assert(tr[u].add == 0);
        tr[u].ls = tr[u].rs = 0;
        tr[u].o = targ;
        tr[u].v = targ.c - (rk-1);
        pushup(u);
    }
    LL bsearch(int u) {
        assert(tr[u].mxv > 0);
        pushdown(u);
        if (tr[u].rs && tr[tr[u].rs].mxv > 0) return bsearch(tr[u].rs);
        if (tr[u].v > 0) return tr[u].o.t;
        return bsearch(tr[u].ls);
    }
    void debug(int u) {
        if (!u) return;
        pushdown(u);
        debug(tr[u].ls);
        pdbg("{%lld,%lld}%lld ", tr[u].o.c, tr[u].o.t==INF?-1:tr[u].o.t, tr[u].v);
        debug(tr[u].rs);
    }
} f;

int main() {
    std::cin.tie(nullptr) -> sync_with_stdio(false);
    int n, q;
    std::cin >> n >> q;
    for (int i = 1; i <= n; i++) {
        std::cin >> a[i].c >> a[i].t;
        if (a[i].t == -1) a[i].t = INF;
    }
    std::copy(a+1, a+1+n, mp+1);
    std::sort(a+1, a+1+n);
    int rt = 0;
    for (int i = 1; i <= n; i++) {
        f.targ = a[i];
        f.reinit(i, i);
        rt = f.merge(rt, i);
    }
    auto output = [&] () {
        if (f.tr[rt].mxv <= 0) std::cout << 0 << '\n';
        else {
            LL res = f.bsearch(rt);
            std::cout << (res == INF ? -1 : res) << '\n';
        }
    };
    output();
    // f.debug(rt); pdbg("\n\n\n");
    
    while (q--) {
        int id; LL c, t;
        std::cin >> id >> c >> t;
        if (t == -1) t = INF;
        Dog targ = mp[id];
        
        f.targ = targ;
        auto [l, m, r] = f.split(rt);
        f.tr[r].pull(1);
        // f.debug(l),pdbg("     |     "),f.debug(m),pdbg("    |     "),f.debug(r),pdbg("\n");
        rt = f.merge(l, r);
        // f.debug(rt),pdbg("\n\n");
        
        f.targ = {c, t};
        std::tie(l, r) = f.lowerbound(rt);
        f.tr[r].pull(-1);
        f.reinit(m, f.tr[l].sz + 1);
        // f.debug(l),pdbg("     |     "),f.debug(m),pdbg("    |     "),f.debug(r),pdbg("\n");
        rt = f.merge(f.merge(l, m), r);
        // f.debug(rt),pdbg("\n\n\n");

        output();
        mp[id] = {c, t};
    }
}