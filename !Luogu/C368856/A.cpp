#include <bits/stdc++.h>
constexpr int N = 100005;
char s[N];
int main() {
    int T;
    scanf("%d", &T);
    while (T--) {
        scanf("%s", s);
        int n = strlen(s);
        if (n <= 5) { puts("0"); continue; }
        int up=0, lo=0, nu=0, sp=0, uk=0;
        for (int i = 0; i < n; i++) {
            if (s[i] >= 'A' && s[i] <= 'Z') ++up;
            else if (s[i] >= 'a' && s[i] <= 'z') ++lo;
            else if (s[i] >= '0' && s[i] <= '9') ++nu;
            else if (s[i] == '!') ++sp;
            else ++uk;
        }
        if (uk > 0) {
            if (uk >= !sp + !up + !lo + !nu) puts("4");
            else puts("3");
        } else if (sp) {
            if (up && lo && nu) puts("4");
            else puts("3");
        }
        else if ((up||lo) && nu) puts("2");
        else puts("1");
    }
}