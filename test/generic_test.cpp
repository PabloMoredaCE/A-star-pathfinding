#include <astar/astar.h>

#include <vector>
#include <cassert>
#include <iostream>

int main() {

  astar::AStar<int> search;
  auto result = search.run(0,
    [](int state) {
      std::vector<astar::Transition<int>> transitions;

      if (state < 10) {
        transitions.push_back({state + 1, 1});
      }

      if (state <= 8) {
        transitions.push_back({state + 2, 1});
      }

      return transitions;
    },

    [](int state) {
      return (10 - state + 1) / 2;
    },

    [](int state) {
      return state == 10;
    }
  );

  assert(result.found);
  assert(result.total_cost == 5);
  assert(result.path.front() == 0);
  assert(result.path.back() == 10);

  for (int state : result.path) {
    std::cout << state << ' ';
  }

  std::cout << "\nTotal cost: " << result.total_cost << '\n';

  std::cout << "Generic A* test passed\n";

  return 0;
}