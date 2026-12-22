#include <bits/extc++.h>
using PQ = __gnu_pbds::priority_queue<int64_t>;
constexpr int N = 300005;
#ifdef CLANGD
# define N 35
#endif
int fa[N], dis[N], cnt[N]; // cnt 是当前维护拐点斜率 >= 0 的数量
PQ q[N];
int main() {
    int n, m;
    scanf("%d%d", &n, &m); n += m;
    for (int i = 2; i <= n; i++)
        scanf("%d%d", &fa[i], &dis[i]);
    for (int i = 1; i <= n; i++)
        q[i].push(0), q[i].push(0);
    for (int i = n; i > 1; i--) {
        while (--cnt[i] > 0) q[i].pop();
        auto x2 = q[i].top(); q[i].pop();
        auto x1 = q[i].top(); q[i].pop();
        q[i].push(x1 + dis[i]), q[i].push(x2 + dis[i]);
        q[fa[i]].join(q[i]), ++cnt[fa[i]];
    }
    while (cnt[1]-- > 0) q[1].pop();
    int64_t ans = std::accumulate(dis+2, dis+1+n, 0LL);
    // fprintf(stderr, "%ld ", q[1].top());
    for (; !q[1].empty(); q[1].pop()) {
        // fprintf(stderr, "%ld ", q[1].top());
        ans -= q[1].top();
    }
    printf("%ld\n", ans);
}