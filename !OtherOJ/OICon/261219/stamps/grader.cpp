#include "stamps.h"
#include <cstdio>
#include <utility>

int main() {
    int n, total = 0;
    if (std::scanf("%d", &n) != 1 || n < 1 || n > 99999) return 1;
    std::vector<int> c(n);
    for (int& x : c) {
        if (std::scanf("%d", &x) != 1 || x < 1 || x > 100000 - total) return 1;
        total += x;
    }
    if (total <= n) return 1;
    std::fclose(stdin);
    auto ans = first_repeat(n, std::move(c));
    if (ans.size() != static_cast<std::size_t>(n)) return 1;
    for (int x : ans) if (x < 0 || x >= 998244353) return 1;
    for (int i = 0; i < n; ++i)
        std::printf("%d%c", ans[i], i + 1 == n ? '\n' : ' ');
    return 0;
}
