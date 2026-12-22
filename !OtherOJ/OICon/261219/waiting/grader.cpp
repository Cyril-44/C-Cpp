#include "waiting.h"

#include <cstdio>
#include <utility>
#include <vector>

namespace {
struct TestCase {
  int n, m;
  std::vector<int> d, c, a, w;
};
}  // namespace

int main() {
  int t;
  if (std::scanf("%d", &t) != 1 || t < 1 || t > 10000) return 1;

  std::vector<TestCase> tests(t);
  int stops = 0, passengers = 0;
  for (auto& [n, m, d, c, a, w] : tests) {
    if (std::scanf("%d%d", &n, &m) != 2 || n < 2 || n > 200000 - stops ||
        m < 1 || m > 200000 - passengers)
      return 1;
    stops += n;
    passengers += m;
    d.resize(n);
    c.resize(n);
    a.resize(m);
    w.resize(m);
    for (int i = 0; i < n; ++i)
      if (std::scanf("%d%d", &d[i], &c[i]) != 2) return 1;
    for (int i = 0; i < m; ++i)
      if (std::scanf("%d%d", &a[i], &w[i]) != 2) return 1;
  }
  std::fclose(stdin);

  for (auto& [n, m, d, c, a, w] : tests) {
    const auto result = extra_cost(n, m, std::move(d), std::move(c),
                                   std::move(a), std::move(w));
    if (result.size() != static_cast<std::size_t>(n)) return 1;
    for (int i = 0; i < n; ++i)
      std::printf("%lld%c", result[i], i + 1 == n ? '\n' : ' ');
  }
  return 0;
}
