#include <bits/stdc++.h>
using LL = long long;
std::mt19937 rng(std::random_device{}());
template<typename T> T rnd(T l, T r) {
    return std::uniform_int_distribution<T>(l,r)(rng);
}
int main() {
    int n = 10, q = 10000;
    printf("%d %d\n", n, q);
    for (int i = 1; i <= n; i++)
        printf("%lld %lld\n", rnd(LL(0), LL(10)), rnd(0,9) > 2 ? rnd(LL(0), LL(10)) : -1LL);
    for (int i = 1; i <= q; i++)
        printf("%d %lld %lld\n", rnd(1, n), rnd(LL(0), LL(10)), rnd(0,9) > 2 ? rnd(LL(0), LL(10)) : -1LL);
}