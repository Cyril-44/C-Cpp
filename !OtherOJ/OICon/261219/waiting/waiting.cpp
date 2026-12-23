#include "waiting.h"
using LL = long long;
using Vi = std::vector<int>;
std::vector<LL> extra_cost(int n, int m, Vi d, Vi c, Vi a, Vi w) {
    auto calc = [](Vi d, Vi c, Vi a, Vi w) {
        int n = d.size(), m = a.size();
        int i = 0, j = 0;
        std::vector<LL> res(n);
        for (; i < n; i++)
            for (int x = c[i]; x--; j++)
                res[i] += 1LL * (d[i] - a[j]) * w[j];
        return res;
    };
    auto pre = calc(d, c, a, w);
    a.insert(a.begin(), 0), w.insert(w.begin(), 0);
    auto suf = calc(d, c, a, w);
    for (int i = 1; i < n; i++) pre[i] += pre[i-1];
    for (int i = n-2; i >= 0; i--) suf[i] += suf[i+1];
    std::vector<LL> ans(n);
    ans[0] = suf[0];
    for (int i = 1; i < n-1; i++)
        ans[i] = pre[i-1] + suf[i];
    return ans;
}
