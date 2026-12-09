#include <bits/stdc++.h>
template<typename T> inline T rnd(T l, T r) {
    static std::mt19937 rng(std::random_device{}());
    return std::uniform_int_distribution<T>(l,r)(rng);
}
constexpr int N = 7e5;
int main() {
    int n = N, a = rnd(1, N), b = rnd(1, N), c = rnd(1, N);
    printf("%d %d %d %d\n", n, a, b, c);
    for (int i = 1; i <= n; i++)
        printf("%d %d %d\n", rnd(1, a), rnd(1, b), rnd(1, c));
}