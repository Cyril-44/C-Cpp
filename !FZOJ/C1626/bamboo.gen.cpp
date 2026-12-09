#include <bits/stdc++.h>
template<typename T> inline int rnd(T l, T r) {
    static std::mt19937 rng(std::random_device{}());
    return std::uniform_int_distribution<T>(l, r)(rng);
}
int main() {
    int n = 25, m = rnd(1, 10000);
    printf("%d %d\n", n, m);
    for (int i = 1; i <= n; i++)
        printf("%d ", rnd(1, 10));
}