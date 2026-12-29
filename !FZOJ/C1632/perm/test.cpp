#include <bits/stdc++.h>
uint64_t f(uint64_t x) {
	x ^= x << 13;
	x ^= x >> 7;
	x ^= x << 17;
	return x;
}
uint64_t pre(uint64_t x) {
    // Rollback x ^= x << 17
    x ^= (x & (1<<17)-1) << 17;
    x ^= (x & (1<<34)-1) << 34;
    // Rollback x ^= x >> 7
    x ^= (x>>64-7<<64-7) >> 7;
    x ^= (x>>64-14<<64-14) >> 14;
    x ^= (x>>64-28<<64-28) >> 28;
    x ^= (x>>64-56<<64-56) >> 56;
    // Rollback x ^= x << 13
    x ^= (x & (1<<13)-1) << 13;
    x ^= (x & (1<<26)-1) << 26;
    x ^= (x & (1<<52)-1) << 52;
    return x;
}
int main() {
    int n;
    scanf("%d", &n);
    /* for (uint64_t s = 0; s <= 1000; s++) {
        uint64_t x = f(s);
        for (int i = 1; i <= n; i++) {
            x = f(x);
            printf("%lu%c", x, " \n"[i==n]);
        }

    } */
    /* int cnt = 0;
    for (int i = 1; i <= n; i++)
        cnt += __builtin_ctz(i);
    printf("%d\n", cnt); */
    printf("%d\n", __builtin_parity(0));
}