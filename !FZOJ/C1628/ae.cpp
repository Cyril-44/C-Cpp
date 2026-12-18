#include <bits/stdc++.h>
int a[50], cnt[50];
int main() {
    int n;
    scanf("%d", &n);
    for (int i = 1; i <= n; i++)
        a[(i-1)*3+1] = a[(i-1)*3+2] = a[i*3] = i;
    int ans = 0;
    do {
        memset(cnt, 0, sizeof(int) * (n+1));
        int vali = 0;
        for (int i = 1; i <= n; i++) {
            if (!cnt[a[i]]) ++vali;
            if (cnt[a[i]] == 1) --vali;
            ++cnt[a[i]];
        }
        if (vali == n) continue;
        bool flg = true;
        for (int i = n+1; i <= n*3; i++) {
            if (!cnt[a[i]]) ++vali;
            if (cnt[a[i]] == 1) --vali;
            ++cnt[a[i]];
            if (cnt[a[i-n]] == 1) --vali;
            if (cnt[a[i-n]] == 2) ++vali;
            --cnt[a[i-n]];
            if (vali == n) { flg = false; break; }
        }
        ans += flg;
    } while (std::next_permutation(a+1, a+1+3*n));
    printf("%d\n", ans);
}