#include <astar/astar.h>

#include <cassert>
#include <iostream>
#include <vector>
#include <utility>
#include <functional>
#include <cstddef>

using astar::AStar;
using astar::Transition;

using Graph = std::vector<std::vector<Transition<int>>>;


// Test 1: Generic integer states
void test_integer_states() {

  AStar<int> search;

  auto result = search.run(
    0,

    [](int state) {
      std::vector<Transition<int>> next;

      if (state < 10) {
        next.push_back({state + 1, 1});
      }

      if (state <= 8) {
        next.push_back({state + 2, 1});
      }

      return next;
    },

    [](int state) {
      return (11 - state) / 2;
    },

    [](int state) {
      return state == 10;
    }
  );

  assert(result.found);
  assert(result.total_cost == 5);

  assert((result.path ==
    std::vector<int>{0, 2, 4, 6, 8, 10}));

  std::cout << "[PASS] Integer states\n";
}


// Test 2: Initial state is already the goal
void test_initial_goal() {

  AStar<int> search;

  auto result = search.run(
    0,

    [](int) {
      return std::vector<Transition<int>>{};
    },

    [](int) { return 0; },

    [](int state) { return state == 0; }
  );

  assert(result.found);
  assert(result.total_cost == 0);
  assert(result.path.size() == 1);
  assert(result.path.front() == 0);

  assert(result.stats.expanded_nodes == 0);
  assert(result.stats.generated_nodes == 0);

  std::cout << "[PASS] Initial state is goal\n";
}


// Test 3: Unreachable goal
void test_unreachable_goal() {

  AStar<int> search;

  auto result = search.run(
    0,

    [](int state) {
      std::vector<Transition<int>> next;

      if (state < 3) {
        next.push_back({state + 1, 1});
      }

      return next;
    },

    [](int) { return 0; },

    [](int state) { return state == 10; }
  );

  assert(!result.found);
  assert(result.path.empty());
  assert(result.stats.expanded_nodes == 4);

  std::cout << "[PASS] Unreachable goal\n";
}


// Test 4: Weighted graph
void test_weighted_graph() {

  Graph graph = {
    {{1, 10}, {2, 2}},
    {{3, 1}},
    {{1, 2}, {3, 10}},
    {}
  };

  AStar<int> search;

  auto result = search.run(
    0,

    [&](int state) {
      return graph[state];
    },

    [](int) { return 0; },

    [](int state) { return state == 3; }
  );

  assert(result.found);
  assert(result.total_cost == 5);

  assert((result.path ==
    std::vector<int>{0, 2, 1, 3}));

  std::cout << "[PASS] Weighted graph\n";
}


// Test 5: Improve an open node
void test_open_improvement() {

  Graph graph = {
    {{1, 10}, {2, 1}},
    {{3, 1}},
    {{1, 1}},
    {}
  };

  AStar<int> search;

  auto result = search.run(
    0,

    [&](int state) {
      return graph[state];
    },

    [](int) { return 0; },

    [](int state) { return state == 3; }
  );

  assert(result.found);
  assert(result.total_cost == 3);

  assert((result.path ==
    std::vector<int>{0, 2, 1, 3}));

  std::cout << "[PASS] Open node improvement\n";
}


// Test 6: Reopen a closed node
void test_closed_reopening() {

  Graph graph = {
    {{1, 3}, {2, 1}},
    {{3, 3}},
    {{1, 1}},
    {}
  };

  // Admissible but inconsistent heuristic
  std::vector<int> heuristic = {0, 0, 4, 0};

  AStar<int> search;

  auto result = search.run(
    0,

    [&](int state) {
      return graph[state];
    },

    [&](int state) {
      return heuristic[state];
    },

    [](int state) { return state == 3; }
  );

  assert(result.found);
  assert(result.total_cost == 5);

  assert((result.path ==
    std::vector<int>{0, 2, 1, 3}));

  assert(result.stats.expanded_nodes == 4);

  std::cout << "[PASS] Closed node reopening\n";
}


// Test 7: Lazy deletion
void test_lazy_deletion() {

  Graph graph = {
    {{1, 10}, {2, 1}},
    {},
    {{1, 1}}
  };

  AStar<int> search;

  auto result = search.run(
    0,

    [&](int state) {
      return graph[state];
    },

    [](int) { return 0; },

    [](int) { return false; }
  );

  assert(!result.found);

  // The obsolete heap entry must not be expanded.
  assert(result.stats.expanded_nodes == 3);
  assert(result.stats.generated_nodes == 3);

  std::cout << "[PASS] Lazy deletion\n";
}


// Test 8: Path reconstruction
void test_path_reconstruction() {

  Graph graph = {
    {{1, 2}},
    {{2, 3}},
    {{3, 4}},
    {}
  };

  AStar<int> search;

  auto result = search.run(
    0,

    [&](int state) {
      return graph[state];
    },

    [](int) { return 0; },

    [](int state) { return state == 3; }
  );

  assert(result.found);
  assert(result.total_cost == 9);

  assert((result.path ==
    std::vector<int>{0, 1, 2, 3}));

  std::cout << "[PASS] Path reconstruction\n";
}


// Test 9: Reuse the same search object
void test_repeated_search() {

  AStar<int> search;

  auto successors = [](int state) {
    std::vector<Transition<int>> next;

    if (state < 10) {
      next.push_back({state + 1, 1});
    }

    return next;
  };

  auto heuristic = [](int) {
    return 0;
  };

  auto first = search.run(
    0,
    successors,
    heuristic,
    [](int state) { return state == 5; }
  );

  auto second = search.run(
    0,
    successors,
    heuristic,
    [](int state) { return state == 3; }
  );

  assert(first.found);
  assert(second.found);

  assert(first.total_cost == 5);
  assert(second.total_cost == 3);

  assert(first.stats.expanded_nodes == 5);
  assert(second.stats.expanded_nodes == 3);

  std::cout << "[PASS] Repeated search\n";
}


// Test 10: Custom state and hash
struct Position {

  int row;
  int col;

  bool operator==(const Position& other) const {
    return row == other.row && col == other.col;
  }
};


struct PositionHash {

  std::size_t operator()(const Position& p) const noexcept {

    auto h1 = std::hash<int>{}(p.row);
    auto h2 = std::hash<int>{}(p.col);

    return h1 ^ (
      h2 + 0x9e3779b9 + (h1 << 6) + (h1 >> 2)
    );
  }
};


void test_custom_state() {

  AStar<Position, PositionHash> search;

  auto result = search.run(
    Position{0, 0},

    [](const Position& p) {
      std::vector<Transition<Position>> next;

      if (p.row < 2) {
        next.push_back({
          {p.row + 1, p.col}, 1
        });
      }

      if (p.col < 2) {
        next.push_back({
          {p.row, p.col + 1}, 1
        });
      }

      return next;
    },

    [](const Position& p) {
      return (2 - p.row) + (2 - p.col);
    },

    [](const Position& p) {
      return p.row == 2 && p.col == 2;
    }
  );

  assert(result.found);
  assert(result.total_cost == 4);
  assert(result.path.size() == 5);

  assert((result.path.front() == Position{0, 0}));
  assert((result.path.back() == Position{2, 2}));

  std::cout << "[PASS] Custom state and hash\n";
}


// Test 11: Stable tie-breaking
void test_tie_breaking() {

  Graph graph = {
    {{1, 1}, {2, 1}},
    {{3, 1}},
    {{3, 1}},
    {}
  };

  AStar<int> search;

  auto result = search.run(
    0,

    [&](int state) {
      return graph[state];
    },

    [](int) { return 0; },

    [](int state) { return state == 3; }
  );

  assert(result.found);
  assert(result.total_cost == 2);

  assert((result.path ==
    std::vector<int>{0, 1, 3}));

  std::cout << "[PASS] Stable tie-breaking\n";
}


int main() {

  std::cout << "Generic A* library test suite\n";
  std::cout << "-----------------------------\n";

  test_integer_states();
  test_initial_goal();
  test_unreachable_goal();
  test_weighted_graph();
  test_open_improvement();
  test_closed_reopening();
  test_lazy_deletion();
  test_path_reconstruction();
  test_repeated_search();
  test_custom_state();
  test_tie_breaking();

  std::cout << "-----------------------------\n";
  std::cout << "All 11 tests passed\n";

  return 0;
}