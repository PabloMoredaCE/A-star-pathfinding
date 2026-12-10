# Usage & API Reference

[Back to README](../README.md) | [Performance Analysis](PERFORMANCE.md)

This document describes how to build, execute, test and integrate the generic A* search library into external C++ projects.

## Table of Contents

- [Requirements](#requirements)
- [Installation](#installation)
- [Weighted-Grid Application](#weighted-grid-application)
- [External Project Integration](#external-project-integration)
- [Generic Library API](#generic-library-api)
- [Complete Example](#complete-example)
- [Custom States and Hashing](#custom-states-and-hashing)
- [Search Results](#search-results)
- [Performance Statistics](#performance-statistics)
- [Testing](#testing)
- [Requirements and Limitations](#requirements-and-limitations)

---

## Requirements

- C++23-compatible compiler.
- GNU Make.
- Git.

The search library depends exclusively on the C++ Standard Library.

Python, Matplotlib and NumPy are only required for benchmark generation and visualization.

---

## Installation

### Clone the Repository

```bash
git clone https://github.com/PabloMoredaCE/A-star-pathfinding.git
cd A-star-pathfinding
```

### Build

```bash
make
```

The executable is generated at:

```text
build/astar
```

### Clean

```bash
make clean
```

### Rebuild

```bash
make rebuild
```

The default compilation flags are:

```text
-std=c++23 -Wall -Wextra -O3
```

---

## Weighted-Grid Application

The repository includes the original weighted-grid pathfinding problem as an example application of the generic search library.

### Execution

```bash
./build/astar <input_file> <search_output> <path_output>
```

| Argument | Description |
| :--- | :--- |
| `input_file` | Text file containing the environment |
| `search_output` | File containing the resulting path and cost |
| `path_output` | File containing the environment with the solution path |

Example:

```bash
./build/astar test/entorno1-eval.txt search.txt path.txt
```

The application loads a grid, identifies the initial and destination positions, executes A* and outputs the resulting path and performance statistics.

### Environment Representation

The environment is represented as a rectangular two-dimensional grid of integer values.

| Value | Meaning |
| :---: | :--- |
| -1 | Obstacle |
| 0 | Initial position |
| 10 | Destination |
| Other positive integers | Traversable cells, with the value representing their traversal cost |

The values `2`, `5` and `8` were selected as traversal costs for the benchmark environments.

However, the application is not restricted to these specific values.

Example environment:

```text
0 2 5 2 2
2 -1 -1 5 2
5 2 8 2 2
2 2 -1 5 2
2 2 2 2 10
```

The destination has a traversal cost of 2.

### Weighted Manhattan Heuristic

The application currently uses:

$$
h(n) = 2 \cdot (|x_n-x_g|+|y_n-y_g|)
$$

The heuristic assumes a minimum forward traversal cost of 2.

If terrain costs below 2 are introduced, the heuristic multiplier should be adjusted accordingly to preserve admissibility.

These restrictions apply to the weighted-grid application rather than the generic search library.

---

## External Project Integration

The generic A* implementation is a header-only library.

No separate compilation or linking of the library is required.

### Direct Integration

Add the repository's `include/` directory to your compiler's include path and include:

```cpp
#include <astar/astar.h>
```

For example, assuming the library headers are available in your project's `include/` directory:

```bash
g++ -std=c++23 -O3 -Iinclude main.cpp -o main
```

### Git Submodule

Alternatively, the library can be included as a Git submodule.

From the external project's root directory:

```bash
git submodule add \
  https://github.com/PabloMoredaCE/A-star-pathfinding.git \
  external/A-star-pathfinding
```

To use a specific implementation milestone:

```bash
cd external/A-star-pathfinding
git checkout astar-generic
cd ../..
```

Compile the external application with:

```bash
g++ -std=c++23 -O3 \
  -Iexternal/A-star-pathfinding/include \
  main.cpp -o main
```

When cloning a repository containing the library as a submodule:

```bash
git submodule update --init --recursive
```

---

## Generic Library API

The search engine is defined within the `astar` namespace.

```cpp
template<typename State, typename Hash = std::hash<State>>
class AStar;
```

### Template Parameters

| Parameter | Description |
| :--- | :--- |
| `State` | Representation of a problem configuration |
| `Hash` | Hash function compatible with the state type |

The hash parameter defaults to `std::hash<State>`.

For custom state types without a standard hash specialization, a compatible hash function must be provided.

### Search Interface

```cpp
astar::AStar<State, Hash> search;

auto result = search.run(
  initial_state,
  successors,
  heuristic,
  is_goal
);
```

The search interface accepts four problem-specific parameters.

| Parameter | Responsibility |
| :--- | :--- |
| `initial_state` | Initial configuration of the problem |
| `successors` | Generate reachable states and transition costs |
| `heuristic` | Estimate the remaining cost |
| `is_goal` | Determine whether a state satisfies the goal |

### Successor Function

The successor function receives a state and returns a vector of transitions.

```cpp
std::vector<astar::Transition<State>>
```

A transition represents a reachable state and the cost of moving to it.

```cpp
template<typename State>
struct Transition {
  State state;
  int cost;
};
```

Example:

```cpp
[](int state) {
  return std::vector<astar::Transition<int>>{
    {state + 1, 1},
    {state + 2, 1}
  };
}
```

The search engine calculates accumulated costs, evaluation costs and parent states internally.

### Heuristic Function

The heuristic receives a state and returns an integer estimate of the remaining cost.

```cpp
[](const State& state) {
  return estimated_cost(state);
}
```

A zero heuristic can be used to perform uniform-cost search:

```cpp
[](const State&) {
  return 0;
}
```

With uniform transition costs, this explores states in increasing search depth, similarly to BFS.

### Goal Condition

The goal function receives a state and determines whether it satisfies the problem's objective.

```cpp
[](const State& state) {
  return state == destination;
}
```

More complex conditions can also be used:

```cpp
[&](const State& state) {
  return all_robots_in_shelters(state);
}
```

The search engine does not require the goal to be represented by a single predefined state.

---

## Complete Example

The following example demonstrates that the library can solve a search problem without requiring a grid or robot.

Starting from integer `0`, each action increases the current value by either one or two. The objective is to reach `10` using the minimum number of actions.

```cpp
#include <astar/astar.h>

#include <iostream>
#include <vector>

int main() {

  astar::AStar<int> search;

  auto result = search.run(
    0,

    [](int state) {
      std::vector<astar::Transition<int>> next;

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

  if (!result.found) {
    return 1;
  }

  for (int state : result.path) {
    std::cout << state << ' ';
  }

  std::cout << "\nTotal cost: "
            << result.total_cost << '\n';

  return 0;
}
```

### Expected Output

```text
0 2 4 6 8 10
Total cost: 5
```

The implementation uses integer states, unit transition costs and a heuristic estimating the minimum number of remaining increments.

---

## Custom States and Hashing

The library supports user-defined state representations.

For example, a two-dimensional coordinate can be represented as:

```cpp
struct Position {
  int row;
  int col;

  bool operator==(const Position&) const = default;
};
```

A compatible hash function can be defined as:

```cpp
struct PositionHash {
  std::size_t operator()(const Position& p) const noexcept {

    auto h1 = std::hash<int>{}(p.row);
    auto h2 = std::hash<int>{}(p.col);

    return h1 ^ (
      h2 + 0x9e3779b9 + (h1 << 6) + (h1 >> 2)
    );
  }
};
```

The search engine is then instantiated as:

```cpp
astar::AStar<Position, PositionHash> search;
```

More complex representations can also be used.

For example, a complete multi-robot configuration:

```cpp
using State = std::vector<std::pair<int, int>>;
```

With a compatible custom hash function:

```cpp
astar::AStar<State, RobotStateHash> search;
```

The hash function must return the same hash value for states considered equal.

See the [independent test suite](../test/astar_test.cpp) for a complete custom-state example.

---

## Search Results

The library returns a self-contained result object.

```cpp
template<typename State>
struct SearchResult {
  bool found{false};

  std::vector<State> path;

  int total_cost{0};

  SearchStats stats;
};
```

| Attribute | Description |
| :--- | :--- |
| `found` | Whether a solution was found |
| `path` | Sequence of states forming the solution |
| `total_cost` | Accumulated solution cost |
| `stats` | Search performance statistics |

Example:

```cpp
if (result.found) {
  std::cout << result.total_cost << '\n';

  for (const auto& state : result.path) {
    // Process the solution state.
  }
}
```

Always check `found` before interpreting the solution cost or accessing the path.

The same search object can be reused for multiple searches. Internal containers and search statistics are reset at the beginning of each execution.

---

## Performance Statistics

The library records the following search statistics:

```cpp
struct SearchStats {
  std::size_t expanded_nodes{0};
  std::size_t generated_nodes{0};
  std::size_t peak_open_size{0};

  double execution_time_ms{0.0};
};
```

| Metric | Definition |
| :--- | :--- |
| `expanded_nodes` | Number of states expanded, excluding the terminating goal |
| `generated_nodes` | Number of successor transitions generated |
| `peak_open_size` | Maximum number of active open states |
| `execution_time_ms` | Internal search time, including path reconstruction |

These statistics are accessed through the search result:

```cpp
const auto& stats = result.stats;

std::cout << "Expanded nodes: "
          << stats.expanded_nodes << '\n';

std::cout << "Generated nodes: "
          << stats.generated_nodes << '\n';

std::cout << "Peak open size: "
          << stats.peak_open_size << '\n';

std::cout << "Execution time: "
          << stats.execution_time_ms << " ms\n";
```

The peak open size measures active states rather than the total number of heap entries, which may include obsolete nodes.

The execution time does not include problem-specific preprocessing performed before calling `run()`.

For a detailed evaluation of these metrics, see the [Performance Analysis](PERFORMANCE.md).

---

## Testing

The library includes an independent test suite implemented using standard C++ assertions.

### Execute Tests

From the repository root:

```bash
make test
```

### Test Coverage

| Test | Responsibility |
| :--- | :--- |
| Generic integer states | Validate template-based state representation |
| Initial state is goal | Validate immediate termination |
| Unreachable goal | Validate unsuccessful search handling |
| Weighted graph | Validate optimal cost selection |
| Open node improvement | Validate cheaper paths to open states |
| Closed node reopening | Validate admissible inconsistent heuristics |
| Lazy deletion | Validate obsolete heap entry handling |
| Path reconstruction | Validate the resulting state sequence |
| Repeated execution | Validate internal state reset |
| Custom state and hash | Validate user-defined state types |
| Stable tie-breaking | Validate insertion-order prioritization |

All 11 independent tests passed during library validation.

The complete test suite is available in [test/astar_test.cpp](../test/astar_test.cpp).

Assertions must remain enabled when compiling the test suite. Do not define `NDEBUG` for test builds.

---

## Requirements and Limitations

The current library assumes:

- Nonnegative integer transition costs.
- Accumulated and evaluation costs that remain within the supported integer range.
- Copyable and equality-comparable state types.
- Compatible state hash functions.
- Successor functions that return valid transitions.
- An admissible heuristic with zero value at goal states when optimality is required.
- Sufficient resources and a suitable search space for termination.

Previously expanded states can be reopened when a cheaper path is discovered, allowing the algorithm to handle admissible but inconsistent heuristics.

The computational cost of hashing and copying states depends on their representation.

For example, hashing a vector of robot positions requires processing its elements, rather than performing a constant-cost operation on a single integer.

### Header Files

| Header | Responsibility |
| :--- | :--- |
| [astar.h](../include/astar/astar.h) | Generic search algorithm |
| [search_node.h](../include/astar/search_node.h) | Search nodes, transitions and comparator |
| [search_result.h](../include/astar/search_result.h) | Search result representation |
| [search_stats.h](../include/astar/search_stats.h) | Performance statistics |

---

[Back to README](../README.md) | [Performance Analysis](PERFORMANCE.md)