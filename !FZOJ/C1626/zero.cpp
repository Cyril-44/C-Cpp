#include <bits/stdc++.h>
constexpr int N = 1000005;
#ifdef CLANGD
# define N 15
#endif
int a[2][N], nxt[3][N];
struct Node { int p, x; };
std::vector<Node> fv[2][N];
int f[N];
template<typename T> inline void umin(T &x, T y) { if (x > y) x = y; }
template<typename T> inline void umax(T &x, T y) { if (x < y) x = y; }
inline void insert(int i, int j, int x) { // Insert candidate status f[i][j]=x
    // fprintf(stderr, "Added status f[%d][%d]=%d\n", i, j, x);
    umax(f[std::max(i, j)], x);
    if (i < j) fv[1][i].push_back({j, x});
    if (i > j) fv[0][j].push_back({i, x});
}
int main() {
    int n;
    scanf("%d", &n);
    for (int i = 1; i <= n; i++) scanf("%d", &a[0][i]);
    for (int i = 1; i <= n; i++) scanf("%d", &a[1][i]);
    int64_t presum[3]{};
    std::unordered_map<int64_t, int> occured[3];
    occured[0][0] = occured[1][0] = occured[2][0] = 0;
    for (int x = 0; x <= 2; x++) std::fill(nxt[x], nxt[x]+n+2, n+1);
    for (int i = 1; i <= n; i++) {
        presum[0] += a[0][i], presum[1] += a[1][i], presum[2] += a[0][i] + a[1][i];
        for (int x = 0; x <= 2; x++) {
            if (occured[x].count(presum[x]))
                nxt[x][occured[x][presum[x]]] = i;
            occured[x][presum[x]] = i;
        }
    }
    for (int x = 0; x <= 2; x++)
        for (int i = n; i >= 0; i--)
            umin(nxt[x][i], nxt[x][i+1]);
    for (int i = 0; i < n; i++) {
        umax(f[nxt[0][i]], f[i] + 1);
        umax(f[nxt[1][i]], f[i] + 1);
        umax(f[nxt[2][i]], f[i] + 1);
        int i0 = n+1, i1 = n+1;
        for (auto t : fv[0][i]) if (t.x == f[i] + 1) umin(i0, t.p);
        for (auto t : fv[1][i]) if (t.x == f[i] + 1) umin(i1, t.p);
        insert(i0, nxt[1][i], f[i] + 2);
        insert(nxt[0][i], i1, f[i] + 2);
        insert(nxt[0][i], nxt[1][i], f[i] + 2);
        // fprintf(stderr, "%d: i0=%d,i1=%d; nxt={%d,%d,%d}; f=%d\n", i, i0, i1, nxt[0][i], nxt[1][i], nxt[2][i], f[i]);
    }
    printf("%d\n", *std::max_element(f+1, f+1+n));
}