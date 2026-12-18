#include <bits/stdc++.h>
constexpr int MOD = 998244353;
int mp[243];
void extract(int x, int *a) { while (x) *a++ = x % 4, x /= 4; }
struct Mint {
    Mint& operator+=(const Mint o) { if ((val += o.val) >= MOD) val -= MOD; return *this; }
    Mint& operator-=(const Mint o) { if ((val -= o.val) < 0) val += MOD; return *this; }
    Mint& operator*=(const Mint o) { val = 1ull * val * o.val % MOD; return *this; }
    friend Mint operator+(Mint x, const Mint y) { return x += y; }
    friend Mint operator-(Mint x, const Mint y) { return x -= y; }
    friend Mint operator*(Mint x, const Mint y) { return x *= y; }
    Mint (int v = 0) : val(v) {}
private: int val;
};
struct Mat {
    constexpr static int X = 164;
    Mint a[X][X];
    friend Mat operator*(const Mat &x, const Mat &y) {
        Mat res{};
        for (int i = 0; i < X; i++)
            for (int j = 0; j < X; j++)
                for (int k = 0; k < X; k++)
                    res.a[i][k] += x.a[i][j] * y.a[j][k];
        return res;
    }
};
int n, m;
void dfs1(int u, int s, int a, int t) {
    if (u == n) {
        trans[]
    }

}
int main() {
    scanf("%d%d", &n, &m);
    
}