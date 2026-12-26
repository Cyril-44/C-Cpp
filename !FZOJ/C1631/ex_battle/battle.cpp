#include <bits/stdc++.h>
constexpr int N = 2000005;
#ifdef CLANGD
#define N 25
#endif
int mxk;
struct BIT {
    int tr[N];
    void upd(int p, int x) { for (; p <= mxk; p += p & -p) tr[p] += x; }
    int sum(int p = mxk) { int res = 0; for (; p > 0; p -= p & -p) res += tr[p]; return res; }
    int sufsum(int p) { return sum() - sum(p-1); }
} fh;

bool np[N];
int p[N/4], mp[N];

bool on[N];
int cnt[N*2], dep[N*2];
int64_t f[N*2], f2[N*2];
std::vector<std::pair<int,int>> g[N*2];
inline void addedg(int u, int v) {
    g[u].emplace_back(v, dep[v] - dep[u]);
    g[v].emplace_back(u, dep[v] - dep[u]);
}
void dfs1(int u, int fa) {
    for (auto [v, w] : g[u]) if (v != fa) {
        dfs1(v, u);
        cnt[u] += cnt[v];
        f[u] += f[v] + 1LL * cnt[v] * w;
    }
}
void dfs2(int u, int fa) {
    for (auto [v, w] : g[u]) if (v != fa) {
        f2[v] += f2[u] + f[u] - f[v] + 1LL * cnt[v] * w + 1LL * (cnt[1] - cnt[v]) * w;
        dfs2(v, u);
    }
}
int main() {
    std::cin.tie(nullptr)->sync_with_stdio(false);
    int n; std::cin >> n;
    for (int i = 1; i <= n; i++) {
        int k; std::cin >> k; k = std::max(k, 1);
        on[k] = 1; ++cnt[k]; mxk = std::max(mxk, k);
    }
    for (int i = 2; i <= mxk; i++) {
        if (!np[i]) p[++p[0]] = i, mp[i] = i;
        for (int j = 1; j <= p[0] && i * p[j] <= mxk; j++) {
            np[i * p[j]] = true;
            mp[i * p[j]] = mp[i];
            if (i % p[j] == 0) break;
        }
    }
    static int sta[N];
    int top = 0, tot = mxk;
    sta[++top] = 1;
    for (int i = 2; i <= mxk; i++) { // 线性建虚树
        int lcadep = fh.sufsum(mp[i]);
        if (lcadep != dep[sta[top]]) {
            while (lcadep < dep[sta[top-1]])
                addedg(sta[top-1], sta[top]), --top;
            if (lcadep != dep[sta[top-1]]) { // 没有 LCA 这个点，新建虚点
                dep[++tot] = lcadep;
                addedg(tot, sta[top]), sta[top] = tot;
            }
            else addedg(sta[top-1], sta[top]), --top;
        }
        for (int x = i; x > 1; x /= mp[x]) fh.upd(mp[x], 1);
        sta[++top] = i;
        dep[i] = fh.sum();
    }
    for (int i = 1; i < top; i++) addedg(sta[i], sta[i+1]);
    dfs1(1, 0);
    dfs2(1, 0);
    int64_t ans = 1ll << 60;
    for (int i = 1; i <= tot; i++) ans = std::min(ans, f[i] + f2[i]);
    printf("%ld\n", ans);
}