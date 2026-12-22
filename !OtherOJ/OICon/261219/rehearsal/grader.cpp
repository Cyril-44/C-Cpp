#include "rehearsal.h"

#include <cstdio>
#include <utility>
#include <vector>

int main() {
  int n;
  if (std::scanf("%d", &n) != 1 || n < 2 || n > 200000) return 1;
  std::vector<int> d(n);
  std::vector<std::vector<int>> a(n);
  int total = 0;
  for (int i = 0; i < n; ++i) {
    if (std::scanf("%d", &d[i]) != 1 || d[i] < 0 || d[i] > 400000 - total)
      return 1;
    total += d[i];
    a[i].resize(d[i]);
    for (int& x : a[i])
      if (std::scanf("%d", &x) != 1 || x < 0 || x >= n) return 1;
  }
  std::fclose(stdin);

  const auto result = restore(n, std::move(d), std::move(a));
  if (const auto* answer = std::get_if<bool>(&result)) {
    std::puts(*answer ? "YES" : "NO");
    return 0;
  }
  const auto& plan = std::get<Plan>(result);
  if (plan.order.size() != static_cast<std::size_t>(n) ||
      plan.swaps.size() > 200000)
    return 1;
  std::puts("YES");
  for (int i = 0; i < n; ++i)
    std::printf("%d%c", plan.order[i], i + 1 == n ? '\n' : ' ');
  std::printf("%zu\n", plan.swaps.size());
  for (auto [x, y] : plan.swaps) std::printf("%d %d\n", x, y);
  return 0;
}
