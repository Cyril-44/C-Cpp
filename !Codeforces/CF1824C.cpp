#include <bits/stdc++.h>
// #define LUOGU
#if defined(ONLINE_JUDGE) && !defined(LUOGU)
# pragma GCC optimize(2, 3, "inline", "unroll-loops", "fast-math", "inline-small-functions", "no-stack-protector", "delete-null-pointer-checks")
# pragma GCC target("tune=native")
#endif
#define Inline __attribute__((always_inline)) inline
#define For(i, s, t) for (int i = (s); i <= (t); ++i)
#define Forv(i, s, t, ...) for (int i = (s), __VA_ARGS__; i <= (t); ++i)
#define roF(i, t, s) for (int i = (t); i >= (s); --i)
#define roFv(i, t, s, ...) for (int i = (t), __VA_ARGS__; i >= (s); --i)
#define Rep(c) for (int tempFor_count = c; tempFor_count; --tempFor_count)
#define Repv(c, ...) for (int tempFor_count = c, __VA_ARGS__; tempFor_count; --tempFor_count)
#define YES return cout << "Yes\n", void()
#define NO return cout << "No\n", void()
#define YESNO(j) cout << ((j) ? "Yes\n" : "No\n")
#define EXIT(s...) return (cout << s), void()
using namespace std;using pii_t=pair<int,int>;using pll_t=pair<int64_t,int64_t>;using veci_t=vector<int>;using vecl_t=vector<int64_t>;Inline int Popcnt(int x){return __builtin_popcount((unsigned)x);}Inline int Popcnt(unsigned x){return __builtin_popcount(x);}Inline int Popcnt(int64_t x){return __builtin_popcountll((uint64_t)x);}Inline int Popcnt(uint64_t x){return __builtin_popcountll(x);}Inline int Log2(int x){return 31-__builtin_clz((unsigned)x|1);}Inline int Log2(unsigned x){return 31-__builtin_clz(x|1);}Inline int Log2(int64_t x){return 63-__builtin_clzll((uint64_t)x|1);}Inline int Log2(uint64_t x){return 63-__builtin_clzll(x|1);}
namespace Solution{
// #define MULTI_TEST_CASES

constexpr int N = 100005;
#ifdef CLANGD
#define N 15
#endif
int a[N];
bool flg[N];
vector<int> tr[N], g2[N];
inline void globalInit() {
    
}
void dfs1(int u, int fa) {
    if (tr[u].size() - bool(fa) == 0) {
        flg[u] = true;
    } else {
        int base = -1;
        flg[u] = true;
        for (int v : tr[u]) if (v != fa) {
            a[v] ^= a[u];
            dfs1(v, u);
            if (flg[v]) {
                if (base == -1) base = a[v];
                else if (a[v] != base) base = 0, flg[u] = false;
            }
            else flg[u] = false;
        }
    }
}
struct SegTr {
    int mn[N * 20], rt[N];
    void inherit(int u, int v) { rt[u] = rt[v]; }
    
};
void dfs2(int u, int fa) {
    std::map<int,int> mp;
    for (int v : g2[u]) if (v != fa) {
        dfs2(v, u);
        ++mp[a[v]];
    }

    
}
inline void solveSingleTestCase() {
    int n;
    cin >> n;
    For(i, 1, n) cin >> a[i];
    Repv(n-1, u, v) {
        cin >> u >> v;
        tr[u].push_back(v);
        tr[v].push_back(u);
    }
    dfs1(1, 0);
    ans = n;
    dfs2(1, 0);
    cout << ans << '\n';
}
}
int main() {
    cin.tie(nullptr) -> sync_with_stdio(false);
    Solution::globalInit();
    int testCases = 1;
#ifdef MULTI_TEST_CASES
    cin >> testCases;
#endif
    while (testCases--) Solution::solveSingleTestCase();
    return 0;
}