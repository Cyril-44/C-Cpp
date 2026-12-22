#pragma once
#include <string>
#include <vector>
#include <variant>
#include <utility>
struct Plan {
    std::vector<int> order;
    std::vector<std::pair<int, int>> swaps;
};
std::variant<bool, Plan> restore(int n, std::vector<int> d,
    std::vector<std::vector<int>> a);
