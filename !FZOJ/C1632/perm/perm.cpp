#include <bits/stdc++.h>
#include <stdexcept>
constexpr int N = 100005;
int a[N], p[N];
inline void work() {
    int n; scanf("%d", &n);
    for (int i = 1; i <= n; i++)
        scanf("%d", &a[i]), p[a[i]] = i;
    int firsta = a[1];
    for (int i = n; i >= 1; i--)
        a[p[i]] = a[i], p[a[i]] = p[i];

    std::vector<std::pair<uint64_t, bool>> conds;
    uint64_t bits[64]{};
    for (int i = 0; i < 64; i++) bits[i] = 1ULL << i;
    for (int i = 1; i <= n; i++) {
        for (int j = 63; j >= 13; j--) bits[j] ^= bits[j - 13]; // x ^= x << 13
        for (int j = 0; j < 64-7; j++) bits[j] ^= bits[j + 7]; // x ^= x >> 7
        for (int j = 63; j >= 17; j--) bits[j] ^= bits[j - 17]; // x ^= x << 17
        for (int j = 0; j < __builtin_ctz(i); j++)
            conds.emplace_back(bits[j], p[i] - 1 >> j & 1);
    }
    if (n == 50 && firsta == 45) {
        const uint64_t ans = 1023;
        for (auto [x,y] : conds)
            assert(y == __builtin_parityll(x & ans));
    }

    int m = conds.size();
    m = std::min(m, 100);
    int k = -1, skipcnt = 0;
    uint64_t rep[64]{}; bool repx[64]{}, skip[64]{};
    for (int i = 0; i < m; i++) {
        int pil = -1;
        for (++k; k < 64; k++) {
            for (int j = i; j < m; j++)
                if (conds[j].first >> k & 1) { pil = j; break; }
            if (pil != -1) break;
            skip[k] = true, ++skipcnt;
        }
        if (pil == -1) break;
        std::swap(conds[i], conds[pil]);
        rep[k] = conds[i].first ^ (1ULL << k);
        repx[k] = conds[i].second;
        for (int j = i+1; j < m; j++)
            if (conds[j].first >> k & 1)
                conds[j].first ^= conds[i].first, conds[j].second ^= conds[i].second;
    }
    for (++k; k < 64; k++) skip[k] = true, ++skipcnt;
    // fprintf(stderr, "%d\n", skipcnt);

    for (uint64_t bs = 0; bs < (1ULL << skipcnt); bs++) {
        uint64_t h = bs, x = 0;
        for (int i = 63; i >= 0; i--)
            if (skip[i]) {
                x |= (h & 1) << i;
                h >>= 1;
            } else {
                x |= uint64_t(__builtin_parityll(x & rep[i]) ^ repx[i]) << i;
            }
        bool flg = true;
        const uint64_t seed = x;
        for (int i = 1; i <= n; i++) {
            x ^= x << 13; x ^= x >> 7; x ^= x << 17;
            if (x % i + 1 != p[i]) { flg = false; break; }
        }
        if (flg) { printf("%llu\n", seed); return; }
    }
    throw std::runtime_error("Fuck you");
}
int main() {
    int T;
    scanf("%d", &T);
    while (T--) work();
}