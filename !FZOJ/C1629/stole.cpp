#include <bits/stdc++.h>
int Mod;
struct Mint {
    Mint& operator+=(const Mint o) { if ((val += o.val) >= Mod) val -= Mod; return *this; }
    Mint& operator-=(const Mint o) { if ((val -= o.val) < 0) val += Mod; return *this; }
    Mint& operator*=(const Mint o) { val = 1ull * val * o.val % Mod; return *this; }
    friend Mint operator+(Mint x, const Mint y) { return x += y; } 
    friend Mint operator-(Mint x, const Mint y) { return x -= y; } 
    friend Mint operator*(Mint x, const Mint y) { return x *= y; } 
    Mint pow(int n) const {
        Mint res = 1, b = *this;
        for (; n; n >>= 1, b *= b) if (n & 1) res *= b;
        return res;
    }
    Mint(int v=0) : val(v) {}
    template<typename T> explicit operator T() const { return static_cast<T>(val); }
private: int val;
};
constexpr int N = 10;
std::vector<int> g[N];
int sz[N]; bool vis[N];
void dfs(int u) {
    vis[u] = true, sz[u] = 1;
    for (int v : g[u]) if (!vis[v])
        dfs(v), sz[u] += sz[v];
}
int main() {
    int n, _m;
    scanf("%d%d%d", &n, &_m, &Mod);
    const Mint m = _m;
    if (_m == 1) printf("%d\n", Mint(n).pow(n-2) * Mint(2).pow(n*(n-1)/2 - (n-1)));
    else if (n == 3) printf("%d\n", 3*m*m + m*m*m + 3*Mint(_m*(_m-1LL)/2 % Mod) + 2*m);
    else if (n <= 5 && _m <= 4) {
        std::vector<std::pair<int,int>> edgs;
        for (int i = 1; i <= n; i++)
            for (int j = i+1; j <= n; j++)
                edgs.emplace_back(i, j);
        for (int s = 0; s < (1<<edgs.size()); s++) if (__builtin_popcount(s) == n-1) {
            for (int i = 1; i <= n; i++) g[i].clear();
            for (int i = 0; i < (int)edgs.size(); i++)
                if (s >> i & 1) g[edgs[i].first].push_back(edgs[i].second), g[edgs[i].second].push_back(edgs[i].first);
            memset(sz, 0, sizeof sz);
            dfs(1);
            bool flg = false;
            for (int i = 1; i <= n; i++) if (!sz[i]) { flg = true; break; }
            if (flg) continue;
        }
    }
}