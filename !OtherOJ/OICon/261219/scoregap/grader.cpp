#include "scoregap.h"

#include <cstdio>
#include <utility>
#include <vector>

namespace {
struct TestCase {
  int n;
  std::vector<int> d;
};
}  // namespace

int main() {
  int t;
  if (std::scanf("%d", &t) != 1 || t < 1 || t > 10000) return 1;

  std::vector<TestCase> tests(t);
  int total = 0;
  for (auto& [n, d] : tests) {
    if (std::scanf("%d", &n) != 1 || n < 1 || n > 200000 - total) return 1;
    total += n;
    d.resize(n);
    for (int& x : d)
      if (std::scanf("%d", &x) != 1 || x < 0 || x > n) return 1;
  }
  std::fclose(stdin);

  for (auto& [n, d] : tests) {
    std::printf("%d\n", longest_streak(n, std::move(d)));
  }
  return 0;
}
