#include <bits/stdc++.h>
constexpr int N = 205;
struct Op {
    int o, l, r, v;
} op[N];
int a[N];
int main() {
    int n, m, q;
    scanf("%d%d%d", &n, &m, &q);
    for (int i = 1; i <= m; i++) {
        scanf("%d%d%d", &op[i].o, &op[i].l, &op[i].r);
        if (op[i].o == 1) scanf("%d", &op[i].v);
    }
    while (q--) {
        int l, r;
        scanf("%d%d", &l, &r);
        memset(a, 0, sizeof a);
        int64_t ans = 0;
        for (int i = l; i <= r; i++) {
            if (op[i].o == 1)
                for (int j = op[i].l; j <= op[i].r; j++) a[j] = op[i].v;
            else
                for (int j = op[i].l; j <= op[i].r; j++) ans += a[j];
        }
        printf("%ld\n", ans);
    }
}