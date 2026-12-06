#include <bits/stdc++.h>
constexpr int N = 200005;
int main() {
    int n, k;
    scanf("%d%d", &n, &k);
    int cnt[2]{};
    for (int i = 1; i <= n; i++) {
        int x, y; scanf("%d%d", &x, &y);
        cnt[x+y&1]++;
    }
    printf("%d\n", std::min(n, std::max(cnt[0], cnt[1]) + k));
}