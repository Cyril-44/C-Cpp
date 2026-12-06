#include <bits/stdc++.h>
constexpr int N = 1000005;
int a[N];
struct Node {
    int64_t s; int p;
    bool operator<(const Node &o) const {
        return (__uint128_t)s * o.p < (__uint128_t)p * o.s;
    }
    bool operator==(const Node &o) const {
        return (__uint128_t)s * o.p == (__uint128_t)p * o.s;
    }
} b[N];
bool flg1[N], flg2[N];
int main() {
    int n;
    scanf("%d", &n);
    for (int i = 1; i <= n; i++) {
        scanf("%d", &a[i]);
        b[i] = {b[i-1].s + a[i], i};
    }
    std::sort(b+1, b+1+n);
    int mnid = n+1;
    for (int i = 1, j = 1; i <= n; ) {
        for (; j <= n && b[j] == b[i]; ++j)
            if (mnid < b[j].p) flg1[b[j].p] = true;
        for (; i < j; i++) mnid = std::min(mnid, b[i].p);
    }
    for (int i = n; i >= 1; i--)
        b[i] = {b[i+1].s + a[i], n - i + 1};
    std::sort(b+1, b+1+n);
    mnid = n+1;
    for (int i = 1, j = 1; i <= n; ) {
        for (; j <= n && b[j] == b[i]; ++j)
            if (mnid < b[j].p) flg2[n - b[j].p + 1] = true;
        for (; i < j; i++) mnid = std::min(mnid, b[i].p);
    }
    std::vector<int> ans;
    ans.reserve(n);
    for (int i = 2; i <= n-2; i++)
        if (flg1[i] && flg2[i+1]) ans.push_back(i);
    printf("%zu\n", ans.size());
    for (int x : ans) printf("%d ", x);
    putchar('\n');
}