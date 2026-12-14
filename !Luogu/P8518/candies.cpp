#ifndef ONLINE_JUDGE
#include "candies.h"
#endif
#include <vector>
#include <cstdio>

namespace {
constexpr int N = 200005;
#ifdef CLANGD
# define N 25
#endif
    
using LL = long long;
int q;
class SegTr {
    struct MnMx {
        LL mn, mx; int pmn, pmx;
        friend MnMx operator+(const MnMx &a, const MnMx &b) {
            MnMx res;
            if (a.mn < b.mn || a.mn == b.mn && a.pmn > b.pmn)
                res.mn = a.mn, res.pmn = a.pmn;
            else res.mn = b.mn, res.pmn = b.pmn;
            if (a.mx > b.mx || a.mx == b.mx && a.pmx > b.pmx)
                res.mx = a.mx, res.pmx = a.pmx;
            else res.mx = b.mx, res.pmx = b.pmx;
            return res;
        }
        LL operator()() const { return mx - mn; }
        MnMx& operator+=(LL t) { mn += t, mx += t; return *this; }
    };
    struct Node {
        MnMx dat;
        LL add;
        void pull(LL t) { dat += t, add += t; }
    } tr[N << 2];
    void pushup(int u) { tr[u].dat = tr[u<<1].dat + tr[u<<1|1].dat; }
    void pushdown(int u) {
        if (tr[u].add) {
            tr[u<<1].pull(tr[u].add);
            tr[u<<1|1].pull(tr[u].add);
            tr[u].add = 0;
        }
    }
    int L, R;
    LL X;
    void upd(int u, int l, int r) {
        if (L <= l && r <= R) return tr[u].pull(X);
        int mid = l + r >> 1;
        pushdown(u);
        if (L <= mid) upd(u<<1, l, mid);
        if (mid < R) upd(u<<1|1, mid+1, r);
        pushup(u);
    }
    LL access(int p) {
        int u = 1, l = 0, r = q;
        while (l != r) {
            int mid = l + r >> 1;
            pushdown(u);
            if (p <= mid) r = mid, u = u<<1;
            else l = mid+1, u = u<<1|1;
        }
        return tr[u].dat.mn;
    }
public:
    void update(int l, int r, int x) { L=l, R=r, X=x; upd(1, 0, q); }
    void build(int u = 1, int l = 0, int r = q) {
        tr[u].dat = {0,0,r,r};
        if (l != r) {
            int mid = l + r >> 1;
            build(u<<1, l, mid);
            build(u<<1|1, mid+1, r);
        }
    }
    int bsearch(int c) {
        MnMx now{LL(1e18),LL(-1e18),0,0};
        int u = 1, l = 0, r = q;
        while (l != r) {
            pushdown(u);
            int mid = l + r >> 1;
            if ((now + tr[u<<1|1].dat)() >= c)
                u = u<<1|1, l = mid+1;
            else now = now + tr[u<<1|1].dat, u = u<<1, r = mid;
        }
        now = now + tr[u].dat;
        if (now() < c) return access(q) - now.mn;
        if (now.pmn > now.pmx) return access(q) - access(now.pmn);
        return c - (access(now.pmx) - access(q));
    }
} f;

std::vector<std::pair<int,int>> ops[N];

}

std::vector<int> distribute_candies(std::vector<int> c, std::vector<int> l, std::vector<int> r, std::vector<int> v) {
    int n = c.size();
    q = l.size();
    f.build();
    std::vector<int> s(n);
    for (int i = 0; i < q; i++) {
        ops[l[i]].emplace_back(i+1, v[i]);
        ops[r[i]+1].emplace_back(i+1, -v[i]);
    }
    for (int i = 0; i < n; i++) {
        for (const auto &[p, v] : ops[i])
            f.update(p, q, v);
        s[i] = f.bsearch(c[i]);
    }
    return s;
}
