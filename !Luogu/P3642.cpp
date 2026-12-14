#include <bits/extc++.h>
using PQ = __gnu_pbds::priority_queue<int>;
constexpr int N = 300005;
#ifdef CLANGD
# define N 35
#endif
int fa[N], dis[N];
int main() {
    int n, m;
    scanf("%d%d", &n, &m); n += m;
    for (int i = 2; i <= n; i++)
        scanf("%d%d", &fa[i], &dis[i]);
    for (int i = n; i > 1; i--) {
        
    }
}