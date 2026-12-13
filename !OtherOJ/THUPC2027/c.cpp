#include <bits/stdc++.h>
constexpr int N = 100005;

#define pdbg(...) fprintf(stderr, __VA_ARGS__)

using LL = long long;
constexpr LL INF = 1ll << 61;
constexpr int B = 400, MX = 1e9;
struct Dog {
    LL c, t;
    void norm() {
        if (c > MX) c = MX;
        if (t == -1) t = INF;
    }
    bool operator<(const Dog &o) const { return t < o.t || (t == o.t && c < o.c); }
    bool operator>(const Dog &o) const { return o < *this; }
    bool operator>=(const Dog &o) const { return o <= *this; }
    bool operator==(const Dog &o) const { return t == o.t && c == o.c; }
    bool operator<=(const Dog &o) const { return t < o.t || (t == o.t && c <= o.c); }
} a[N], mp[N];
static std::mt19937 rng(std::random_device{}());
struct Node {
    int ls, rs, sz, c, v, mxv, add;
    unsigned w;
    Node() : ls(),rs(),sz(),c(),v(),mxv(),add(),w(rng()) {}
    void pull(int t) { add = std::min(add+t, MX), v = std::min(v+t, MX), mxv = std::min(mxv+t, MX); }
} tr[30000001];
int bin[20000001];
namespace F {
    void pushup(int u) {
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
        if (tr[u].w < tr[v].w) return pushdown(u), tr[u].rs = merge(tr[u].rs, v), pushup(u), u;
        return pushdown(v), tr[v].ls = merge(u, tr[v].ls), pushup(v), v;
    }
    int targ;
    int tot;
    std::tuple<int,int,int> split(int u) {
        if (!u) return {0, 0, 0};
        const int ls = tr[u].ls, rs = tr[u].rs;
        if (tr[u].c == targ) {
            pushdown(u), tr[u].ls = tr[u].rs = 0, pushup(u);
            return {ls, u, rs};
        }
        if (tr[u].c > targ) {
            pushdown(u), tr[u].ls = 0, pushup(u);
            auto [l, m, r] = split(ls);
            return {l, m, merge(r, u)};
        }
        pushdown(u), tr[u].rs = 0, pushup(u);
        auto [l, m, r] = split(rs);
        return {merge(u, l), m, r};
    }
    std::pair<int,int> lowerbound(int u) {
        if (!u) return {0, 0};
        int ls = tr[u].ls, rs = tr[u].rs;
        if (tr[u].c >= targ) {
            pushdown(u), tr[u].ls = 0, pushup(u);
            auto [l, r] = lowerbound(ls);
            return {l, merge(r, u)};
        }
        pushdown(u), tr[u].rs = 0, pushup(u);
        auto [l, r] = lowerbound(rs);
        return {merge(u, l), r};
    }
    void clone(int& u) {
        tr[++tot] = tr[u];
        u = tot;
    }
    void pushup2(int& u) {
        tr[u].mxv = tr[u].v;
        tr[u].sz = (tr[u].ls ? tr[tr[u].ls].sz : 0) + 1 + (tr[u].rs ? tr[tr[u].rs].sz : 0);
        if (tr[u].ls) tr[u].mxv = std::max(tr[u].mxv, tr[tr[u].ls].mxv);
        if (tr[u].rs) tr[u].mxv = std::max(tr[u].mxv, tr[tr[u].rs].mxv);
    }
    void pushdown2(int& u) {
        clone(u);
        if (tr[u].add) {
            if (tr[u].ls) clone(tr[u].ls), tr[tr[u].ls].pull(tr[u].add);
            if (tr[u].rs) clone(tr[u].rs), tr[tr[u].rs].pull(tr[u].add);
            tr[u].add = 0;
        }
    }
    int merge2(int u, int v) {
        if (!u || !v) return u | v;
        if (tr[u].w < tr[v].w) return pushdown2(u), tr[u].rs = merge2(tr[u].rs, v), pushup2(u), u;
        return pushdown2(v), tr[v].ls = merge2(u, tr[v].ls), pushup2(v), v;
    }
    std::pair<int,int> lowerbound2(int& u) {
        if (!u) return {0, 0};
        int ls = tr[u].ls, rs = tr[u].rs;
        if (tr[u].c >= targ) {
            pushdown2(u), tr[u].ls = 0, pushup2(u);
            auto [l, r] = lowerbound2(ls);
            return {l, merge2(r, u)};
        }
        pushdown2(u), tr[u].rs = 0, pushup2(u);
        auto [l, r] = lowerbound2(rs);
        return {merge2(u, l), r};
    }
    inline int newnode() { return bin[0] ? bin[bin[0]--] : ++tot; }
    inline void reinit(int u, int rk, int c) {
        tr[u] = {};
        tr[u].c = c, tr[u].v = c - rk;
        pushup(u);
    }
    void debug(int u) {
        if (!u) return;
        pushdown(u);
        debug(tr[u].ls);
        pdbg("%lld,%lld ", tr[u].c, tr[u].v);
        debug(tr[u].rs);
    }
}
int rt[405], car[N];
std::multiset<Dog> blk[405];
int main() {
    std::cin.tie(nullptr) -> sync_with_stdio(false);
    int n, q;
    std::cin >> n >> q;
    for (int i = 1; i <= n; i++) {
        std::cin >> a[i].c >> a[i].t;
        a[i].norm();
    }
    std::copy(a+1, a+1+n, mp+1);
    std::sort(a+1, a+1+n);
    int btop = 0;
    for (int i = 1; i <= n; ) {
        ++btop;
        for (int p = i; p <= n; p++) car[p-i] = a[p].c;
        std::sort(car, car+n-i+1);
        for (int p = 0; p <= n-i; p++) {            
            F::reinit(++F::tot, p, car[p]);
            rt[btop] = F::merge(rt[btop], F::tot);
        }
        for (int _ = B; _ && i <= n; ++i, --_)
            blk[btop].insert(a[i]);
        F::debug(rt[btop]);pdbg("\n");
    }
    blk[0].insert({0,0});
    auto output = [&] () {
        int sz = blk[1].size();
        for (int b = 2; b <= btop+1; b++) {
            if (tr[rt[b]].mxv <= sz) {
                LL ans = blk[b].empty() ? INF : blk[b].begin()->t;
                int totbak = F::tot;
                int rrt = rt[b];
                for (auto it = blk[b-1].rbegin(); it != blk[b-1].rend(); ++it) {
                    --sz;
                    int u = ++F::tot;
                    F::targ = it->c;
                    auto [l, r] = F::lowerbound2(rrt);
                    F::reinit(u, tr[l].sz, it->c);
                    // F::debug(l); pdbg("| "); F::debug(u); pdbg("| "); F::debug(r); pdbg("\n");
                    tr[r].pull(-1);
                    rrt = F::merge2(F::merge2(l, u), r);
                    if (tr[rrt].mxv <= sz)
                        ans = std::next(it) != blk[b-1].rend() ? std::next(it)->t : blk[b-2].rbegin()->t;
                    F::debug(rrt); pdbg("\n\n");
                }
                std::cout << (ans == INF ? -1 : ans) << '\n';
                F::tot = totbak;
                break;
            }
            sz += blk[b].size();
        }
    };
    output();
    
    while (q--) {
        int id; Dog d;
        Dog WuSiXian;
        std::cin >> id >> d.c >> d.t;
        d.norm();
        
        for (int b = btop; b >= 1; b--) {
            auto it = blk[b].find(mp[id]);
            if (it != blk[b].end()) {
                blk[b].erase(it);
                for (int j = b; j <= btop; j++) {
                    F::targ = mp[id].c;
                    auto [l, m, r] = F::split(rt[j]);
                    tr[r].pull(1);
                    rt[j] = F::merge(l, r);
                    bin[++bin[0]] = m;
                }
                break;
            }
        }

        for (int b = btop; b >= 1; b--)
            if (*blk[b].begin() <= d || b == 1) {
                blk[b].insert(d);
                for (int j = b; j <= btop; j++) {
                    int u = F::newnode();
                    F::targ = d.c;
                    auto [l, r] = F::lowerbound(rt[j]);
                    tr[r].pull(-1);
                    F::reinit(u, tr[l].sz, d.c);
                    rt[j] = F::merge(F::merge(l, u), r);
                    pdbg("rebuild: "); F::debug(rt[j]); pdbg("\n");
                }
                break;
            }

        output();
        mp[id] = d;
    }
}