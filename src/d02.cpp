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
get_robot_distance(std::vector<std::string> const &lines);
} // namespace

int
main(int argc, char const **argv) {
  tests();
  std::vector<std::string> lines = read_program_input(argc, argv);
  std::println("{}", get_robot_distance(lines));
  return 0;
}

namespace
{
void
tests() {
  {
    std::vector<std::string> const lines{"obbvb"};
    ASSERT(get_robot_distance(lines) == 16);
  }
  {
    std::vector<std::string> const lines{"roygbv"};
    ASSERT(get_robot_distance(lines) == 11);
  }
  {
    std::vector<std::string> const lines{"vbgyor"};
    ASSERT(get_robot_distance(lines) == 30);
  }
  {
    std::vector<std::string> const lines{"vvvvvv"};
    ASSERT(get_robot_distance(lines) == 35);
  }
}

u64
get_robot_distance(std::vector<std::string> const &lines) {
  auto const &program = lines.front();
  auto const waypoints = std::string_view{"roygbv"};

  // build the table
  std::unordered_map<std::pair<char, char>, u64> distances;
  for (auto const &[i, from] : std::views::enumerate(waypoints)) {
    for (u64 j = 0; j < waypoints.size(); ++j) {
      auto const to = waypoints[(static_cast<u64>(i) + j + 1) % waypoints.size()];
      distances[{from, to}] = j + 1;
    }
  }

  u64 robot_distance = 0;
  char last_waypoint = 'r';
  for (auto const &waypoint : program) {
    robot_distance += distances[{last_waypoint, waypoint}];
    last_waypoint = waypoint;
  }
  return robot_distance;
}
} // namespace

