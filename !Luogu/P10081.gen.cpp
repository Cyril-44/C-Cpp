#include <bits/stdc++.h>
template<typename T> inline T rnd(T l, T r) {
    static std::mt19937 rng(std::random_device{}());
    return std::uniform_int_distribution<T>(l, r)(rng);
}
int main() {
    int n = rnd(1, 15), m = rnd(1, 15), q = rnd(1, 15);
    printf("%d %d %d\n", n, m, q);
    for (int i = 1; i <= m; i++) {
        int op = rnd(1, 2), l = rnd(1, n), r = rnd(1, n);
        if (l > r) std::swap(l, r);
        printf("%d %d %d", op, l, r);
        if (op == 1) printf(" %d\n", rnd(1, 8));
        else putchar('\n');
    }
    for (int i = 1; i <= q; i++) {
        int l = rnd(1, m), r = rnd(1, m);
        if (l > r) std::swap(l, r);
        printf("%d %d\n", l, r);
    }
}