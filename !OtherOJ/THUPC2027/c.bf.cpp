#include <bits/stdc++.h>
constexpr int N = 105;
using LL = long long;
constexpr LL INF = 1ll << 61;
struct Dog {
    LL c, t;
    bool operator<(const Dog &o) const { return t < o.t || (t == o.t && c < o.c); }
    bool operator>(const Dog &o) const { return o < *this; }
    bool operator>=(const Dog &o) const { return o <= *this; }
    bool operator==(const Dog &o) const { return t == o.t && c == o.c; }
    bool operator<=(const Dog &o) const { return t < o.t || (t == o.t && c <= o.c); }
} a[N], mp[N];
int main() {
    int n, q;
    scanf("%d%d", &n, &q);
    for (int i = 1; i <= n; i++)
        scanf("%lld%lld", &mp[i].c, &mp[i].t);
    auto work = [&]() {
        std::copy(mp+1, mp+1+n, a+1);
        for (int i = 1; i <= n; i++)
            if (a[i].t == -1) a[i].t = INF;
        std::sort(a+1, a+1+n);
        LL t = 0;
        for (int i = n; i >= 1; i--)
            if (a[i].c - (i-1) > 0) {
                t = a[i].t; break;
            }
        printf("%lld\n", t == INF ? -1 : t);
    };
    work();
    for (int i = 1; i <= q; i++) {
        int id; LL c, t;
        scanf("%d%lld%lld", &id, &c, &t);
        mp[id] = {c, t};
        work();
    }
}
