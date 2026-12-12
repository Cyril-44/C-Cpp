#include <bits/stdc++.h>
#include "b.h"
using Vi = std::vector<int>;
inline Vi till(Vi a, int x) { a.resize(x+1); return a; }
inline Vi operator+(Vi a, const Vi b) { a.insert(a.end(), b.begin(), b.end()); return a; }
int rt;
std::vector<std::pair<int,int>> ans;
Vi dfs(Vi::iterator l, Vi::iterator r) {
    if (l == r) return {};
    if (l+1 == r) { if (Ask(rt, Vi(l,r)+Vi{1})) { ans.emplace_back(rt, *l); return {}; } return Vi(l,r); }
    auto mid = l + (r-l)/2;
    Vi res;
    if (Ask(rt, Vi(l, mid) + Vi{1})) res = res + dfs(l, mid);
    else res = res + Vi(l, mid);
    if (Ask(rt, Vi(mid, r) + Vi{1})) res = res + dfs(mid, r);
    else res = res + Vi(mid, r);
    return res;
}
std::vector<std::pair<int,int> > Solve(int n,int D) {
    ans.clear();
    Vi a = {1};
    for (int i = 2; i <= n; i++) {
        int l = 1, r = (int)a.size() - 1;
        while (l <= r) {
            int mid = l + r >> 1;
            if (Ask(i, till(a, mid))) r = mid - 1;
            else l = mid + 1;
        }
        a.insert(a.begin() + l, i);
    }
    Vi v;
    for (int i = n-1; i >= 0; i--)
        rt = a[i], v = dfs(v.begin(), v.end()) + Vi{rt};
    return ans;
}