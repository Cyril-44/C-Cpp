#include <bits/stdc++.h>
constexpr int N = 200005;
char s[N];
int main() {
    int n, q;
    scanf("%d %s %d", &n, s, &q);
    while (q--) {
        int l, r, k;
        scanf("%d%d%d", &l, &r, &k);
        printf("%lld\n", ((r-l+1LL)*k - 1) % ((int)1e9 + 7));
    }
}