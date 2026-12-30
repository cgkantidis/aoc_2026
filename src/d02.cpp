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
u64
get_max_robot_distance_with_rearrangement(std::vector<std::string> const &lines);
} // namespace

int
main(int argc, char const **argv) {
  tests();
  std::vector<std::string> lines = read_program_input(argc, argv);
  std::println("{}", get_robot_distance(lines));
  std::println("{}", get_max_robot_distance_with_rearrangement(lines));
  return 0;
}

namespace
{
void
tests() {
  // part 1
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

  // part 2
  {
    std::vector<std::string> const lines{"rybryb"};
    ASSERT(get_max_robot_distance_with_rearrangement(lines) == 32);
  }
  {
    std::vector<std::string> const lines{"vrvbvg"};
    ASSERT(get_max_robot_distance_with_rearrangement(lines) == 33);
  }
  {
    std::vector<std::string> const lines{"groovyyoyo"};
    ASSERT(get_max_robot_distance_with_rearrangement(lines) == 55);
  }
  {
    std::vector<std::string> const lines{"roygbvroygbvroygbv"};
    ASSERT(get_max_robot_distance_with_rearrangement(lines) == 103);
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
      auto const to =
          waypoints[(static_cast<u64>(i) + j + 1) % waypoints.size()];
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

u64
get_max_robot_distance_with_rearrangement(std::vector<std::string> const &lines) {
  auto program = lines.front();
  auto waypoints = std::string{"roygbv"};

  // build the table
  std::unordered_map<std::pair<char, char>, u64> distances;
  for (auto const &[i, from] : std::views::enumerate(waypoints)) {
    for (u64 j = 0; j < waypoints.size(); ++j) {
      auto const to =
          waypoints[(static_cast<u64>(i) + j + 1) % waypoints.size()];
      distances[{from, to}] = j + 1;
    }
  }

  // one rotate left to get the 'r' at the end, and then one reverse, since the
  // optimal sequence (since we start from an 'r') is to go from 'r'->'r' then
  // from 'r'->'v', then from 'v'->'b' etc.
  std::ranges::rotate(waypoints, waypoints.begin() + 1);
  std::ranges::reverse(waypoints);

  // since we can rearrange the waypoints in the program, we just need to count
  // how many of each waypoint we have
  std::unordered_map<char, u64> counter;
  for (auto const &p : program) {
    counter[p] += 1;
  }

  u64 robot_distance = 0;
  char last_waypoint = 'r';
  for (auto const &to : waypoints) {
    if (auto it = counter.find(to); it != counter.end()) {
      robot_distance += distances[{last_waypoint, to}]
                        + (distances[{to, to}] * (it->second - 1));
      last_waypoint = to;
    }
  }
  return robot_distance;
}
} // namespace
