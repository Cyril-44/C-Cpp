#include <bits/stdc++.h>
constexpr int N = 500005, K = 4, LG = 18;
#ifdef CLANGD
#define N 15
#endif
std::vector<int> fg[N]; // Fail tree
struct ACAMNode {
    int to[K], fail;
    std::vector<int> val;
} ac[N];
int top;
char s[N];
struct PSGT {
    struct Node {
        int sum, ls, rs;
    } tr[N * 10];
    int rt[N], top, P, X, L, R;
    void upd(int &u, int l, int r) {
        tr[++top] = tr[u], u = top;
        if (l == r) { tr[u].sum += X; return; }
        int mid = l + r >> 1;
        P <= mid ? upd(tr[u].ls, l, mid) : upd(tr[u].rs, mid+1, r);
        tr[u].sum = tr[tr[u].ls].sum + tr[tr[u].rs].sum;
    }
    int inq(int u, int l, int r) {
        if (!u) return 0;
        if (L <= l && r <= R) return tr[u].sum;
        int mid = l + r >> 1, res = 0;
        if (L <= mid) res += inq(tr[u].ls, l, mid);
        if (mid < R) res += inq(tr[u].rs, mid+1, r);
        return res;
    }
    void fork(int fr, int to) { rt[to] = rt[fr]; }
    void update(int i, int p, int x=1) { P=p, X=x, upd(rt[i], 0, 1e3); }
    int inquire(int i, int p) { L=p, R=1e3; return L>R?0 : inq(rt[i], 0, 1e3); }
} fs;
int dfn[N], st[N][LG+1], dfntop;
void dfs(int u, int fadfn) {
    dfn[u] = ++dfntop;
    fs.fork(fadfn, dfn[u]);
    for (int w : ac[u].val) fs.update(dfn[u], w);
    st[dfn[u]][0] = fadfn;
    for (int v : fg[u]) dfs(v, dfn[u]);
}
inline int lca(int l, int r) {
    if (l == r) return l;
    if (l > r) std::swap(l, r);
    const int k = std::__lg(r - l++);
    return std::min(st[l][k], st[r - (1<<k) + 1][k]);
}
int main() {
    int n, m;
    scanf("%d%d", &n, &m);
    for (int _i = 1; _i <= n; _i++) {
        int w; scanf(" %s%d", s, &w);
        int u = 0;
        for (int p = 0; s[p]; p++) {
            int &v = ac[u].to[s[p] - 'a'];
            if (!v) v = ++top;
            u = v;
        }
        ac[u].val.push_back(w);
    }
    static int que[N];
    int hd = 0, tl = 0;
    for (int k = 0; k < K; k++)
        if (ac[0].to[k]) que[tl++] = ac[0].to[k];
    while (hd != tl) {
        int u = que[hd++];
        for (int k = 0; k < K; k++) {
            int &v = ac[u].to[k];
            if (v)
                ac[v].fail = ac[ac[u].fail].to[k], que[tl++] = v;
            else
                v = ac[ac[u].fail].to[k];
        }
    }
    for (int i = 1; i <= top; i++)
        fg[ac[i].fail].push_back(i);
    for (int v : fg[0]) dfs(v, 0);
    for (int k = 1; k <= LG; k++)
        for (int i = 0; i + (1<<k) - 1 <= top; i++)
            st[i][k] = std::min(st[i][k-1], st[i + (1<<k-1)][k-1]);
    
    for (int _i = 1; _i <= m; _i++) {
        int x; scanf(" %s%d", s, &x);
        std::map<int, int> virt;
        for (int p = 0, u = 0; s[p]; p++)
            ++virt[dfn[u = ac[u].to[s[p] - 'a']]];
        virt[0] = 0;
        int lastidx = 0;
        for (auto it = ++virt.begin(); it != virt.end(); lastidx = it++->first)
            virt[lca(lastidx, it->first)] += 0;
        for (auto it = virt.rbegin(), it2 = ++virt.rbegin(); it2 != virt.rend(); ++it, ++it2) {
            int fa = lca(it->first, it2->first);
            virt[fa] += it->second;
        }
        lastidx = 0;
        std::vector<std::tuple<int,int,int>> calcs; // (fa, u, cnt): fa --> u (except fa), on the chain all cnt.
        calcs.reserve(virt.size());
        for (auto it = ++virt.begin(); it != virt.end(); lastidx = it++->first) {
            int fa = lca(lastidx, it->first);
            assert(virt.count(fa)); // Must be an edge <fa, u>
            calcs.emplace_back(fa, it->first, it->second);
        }
        auto calc = [&](int v) {
            int cnt = 0;
            for (const auto &[p, u, c] : calcs)
                cnt += fs.inquire(u, (v + c - 1) / c) - fs.inquire(p, (v + c - 1) / c);
            return cnt;
        };
        int l = 1, r = 1e8;
        while (l <= r) {
            int mid = l + r >> 1;
            if (calc(mid) >= x) l = mid + 1;
            else r = mid - 1;
        }
        printf("%d\n", r);
    }
}
