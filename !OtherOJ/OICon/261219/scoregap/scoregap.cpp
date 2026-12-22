#include "scoregap.h"

int longest_streak(int n, std::vector<int> d) {
    d.insert(d.begin(), 0);
    ++n;
    std::vector<int> pre(n), suf(n);
    pre[0] = suf[n-1] = 1;
    for (int i = 1; i < n; i++)
        if (d[i-1] > d[i]) pre[i] = pre[i-1] + 1;
        else pre[i] = 1;
    for (int i = n-2; i >= 0; i--)
        if (d[i+1] > d[i]) suf[i] = suf[i+1] + 1;
        else suf[i] = 1;
    int ans = 0;
    for (int i = 0; i < n; i++)
        if (d[i] == 0) ans = std::max(ans, suf[i] + pre[i] - 2);
        else ans = std::max(ans, std::max(suf[i], pre[i]) - 1);
    return ans;
}

