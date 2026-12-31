#include <bits/stdc++.h>
constexpr int N = 2000005;
char s[N];
int n;
int ans;
inline void work() {
    int sum = 0;
    for (int i = 0; i < n; i++)
        if (s[i] == '+') ++sum;
    for (int i = 0; i < sum; i++)
        if (s[i] == '-') ++ans;
}
void dfs(int i) {
    if (i == n) return work();
    if (s[i] == '?') {
        s[i] = '-'; dfs(i+1);
        s[i] = '+'; dfs(i+1);
        s[i] = '?';
    }
    else dfs(i+1);
}
int main() {
    scanf("%s", s); n = strlen(s);
    dfs(0);
    printf("%d\n", ans);
}