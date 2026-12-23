#include "polygon.h"

#include <cstdio>
#include <iostream>
#include <utility>
#include <vector>

namespace {
struct TestCase {
  int n;
  std::string s;
};
}  // namespace

int main() {
  int t;
  if (std::scanf("%d", &t) != 1 || t < 1 || t > 10000) return 1;

  std::vector<TestCase> tests(t);
  int total = 0;
  for (auto& [n, s] : tests) {
    if (!(std::cin >> n >> s) || n < 3 || n > 300000 - total ||
        s.size() != static_cast<std::size_t>(n))
      return 1;
    total += n;
  }
  std::fclose(stdin);

  for (auto& [n, s] : tests) {
    std::printf("%d\n", min_bicolored_triangles(n, std::move(s)));
  }
  return 0;
}
