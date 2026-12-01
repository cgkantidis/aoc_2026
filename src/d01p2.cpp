#include "utility.hpp"

#include <algorithm>
#include <print> // std::println
#include <ranges>
#include <unordered_map>
#include <vector> // std::vector

namespace
{
void
tests();
u64
get_product_of_three_most_common(std::vector<std::string> const &lines);
} // namespace

int
main(int argc, char const **argv) {
  tests();
  std::vector<std::string> lines = read_program_input(argc, argv);
  std::println("{}", get_product_of_three_most_common(lines));
  return 0;
}

namespace
{
void
tests() {
  std::vector<std::string> const lines{
      "57", "57", "55", "57", "76", "78", "57", "45", "43", "78", "43",
      "76", "43", "78", "57", "45", "57", "76", "43", "43", "76",
  };
  ASSERT(get_product_of_three_most_common(lines) == 193050);
}

u64
get_product_of_three_most_common(std::vector<std::string> const &lines) {
  std::unordered_map<u32, u32> counter;
  for (auto const &line : lines) {
    ++counter[str_to_int<u32>(line)];
  }
  std::vector<std::pair<u32, u32>> number_to_count;
  number_to_count.reserve(counter.size());
  for (auto const &[num, count] : counter) {
    number_to_count.emplace_back(num, count);
  }
  std::ranges::sort(number_to_count, [](auto const &lhs, auto const &rhs) {
    return lhs.second < rhs.second;
  });
  return std::ranges::fold_left(number_to_count | std::views::take(3)
                                    | std::views::keys,
                                u64{1},
                                std::multiplies<>{});
}
} // namespace

