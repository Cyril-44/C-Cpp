#include <bits/stdc++.h>
constexpr int N = 300005;
#ifdef CLANGD
# define N 35
#endif
int n, R, A, B;
std::vector<int> g[N];
int hfa[N], sta[N], dep[N], mxv[N][2];
struct SegTr {
    static constexpr int M = 1 << 19;
    int tr[M << 1];
    void upd(int l, int r, int x) {
        for (int ls = l + M, rs = r + M; ls != rs; ls >>= 1, rs >>= 1) {
            if ()
        }
    }
}
void dfs1(int u, int fa) {
    sta[dep[u]] = u;
    if (dep[u] >= A) hfa[u] = sta[dep[u] - A];
    for (int v : g[u]) if (v != fa) {
        dep[v] = dep[u] + 1;
        dfs1(v, u);
    }
}
int main() {
    scanf("%d%d%d%d", &n, &R, &A, &B);
    for (int i = 1, u, v; i < n; i++) {
        scanf("%d%d", &u, &v);
        g[u].push_back(v);
        g[v].push_back(u);
    }
    dfs1(R, 0);
}