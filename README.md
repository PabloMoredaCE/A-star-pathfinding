# A* Pathfinding - High-Performance C++ Search Library

![Language](https://img.shields.io/badge/Language-C%2B%2B23-00599C?logo=cplusplus)
![Build](https://img.shields.io/badge/Build-Makefile-blue)
![Tests](https://img.shields.io/badge/Tests-11%20passing-brightgreen)
![Library](https://img.shields.io/badge/Library-Header--only-purple)
![Dependencies](https://img.shields.io/badge/Dependencies-STL-orange)

---
A high-performance, generic, header-only A* search library written in modern C++.

Originally developed as a university pathfinding assignment, this project evolved into a study of algorithm optimization, data structures, performance engineering and generic programming.

Through four implementation stages, the original algorithm was optimized and transformed into a reusable search engine capable of solving different search problems without modifying its core implementation.

## Key Results

| Achievement | Result |
| :--- | ---: |
| Maximum measured speedup | **211.85×** |
| Execution time reduction | **99.53%** |
| Largest tested environment | **1,000,000 cells** |
| Search time on a 1000 × 1000 grid | **3.47 s** |
| Independent library tests | **All passed** |
| External C++ dependencies | **None** |

On a 500 × 500 weighted grid, median execution time decreased from **89.45 seconds to 422 milliseconds**, while preserving the solution cost, number of expanded nodes and number of generated nodes.

![Overall Speedup](benchmarks/plots/speedup.svg)

---

## Table of Contents

- [Features](#features)
- [Project Evolution](#project-evolution)
- [Architecture](#architecture)
- [Complexity Analysis](#complexity-analysis)
- [Performance Benchmarks](#performance-benchmarks)
- [Installation](#installation)
- [Usage](#usage)
- [Generic Library API](#generic-library-api)
- [Testing](#testing)
- [Practical Application - Advent of Code](#practical-application-advent-of-code)
- [Benchmark Reproducibility](#benchmark-reproducibility)
- [Project Structure](#project-structure)
- [Limitations and Future Work](#limitations-and-future-work)

---

## Features

- Generic A* implementation using C++ templates.
- Header-only library.
- Configurable state representation and heuristic functions.
- Custom successor generation and goal conditions.
- Support for user-defined hash functions.
- Weighted state transitions.
- Binary heap-based priority queue.
- Hash-based open and closed state lookups.
- Lazy deletion of obsolete heap entries.
- Automatic path reconstruction.
- Integrated performance statistics.
- Independent test suite.
- Reproducible benchmarks and automated visualizations.

The core search engine depends exclusively on the C++ STL.

---

## Project Evolution

The project was developed through four implementation stages, each addressing a specific performance or architectural limitation.

### V1 — Vector-Based A*

The original implementation meant for my university assignment used vectors to represent both the open and closed sets.

Operations such as selecting the best node, checking whether a state had already been discovered and reconstructing the solution path required linear searches.

This implementation served as the performance baseline.

### V2 — Hash-Based Search

The closed set was replaced with an unordered map.

This improved the efficiency of previously expanded state lookups and parent retrieval during path reconstruction.

**Key changes:**

- Hash-based closed set.
- Custom position hashing.
- Average constant-time closed state lookup.

**Measured speedup over V1: 53.28× on a 500 × 500 grid.**

### V3 — Priority Queue and Hash Maps

The open vector was replaced with a binary heap and an auxiliary hash map.

Instead of repeatedly scanning the open set to find the node with the lowest evaluation cost, the priority queue maintains the ordering automatically.

**Key changes:**

- `std::priority_queue` for node selection.
- `std::unordered_map` for open and closed state lookups.
- Cached evaluation costs.
- Lazy deletion.
- Efficient reopening of improved states.

**Measured speedup over V1: 176.23× on a 500 × 500 grid.**

### V4 — Generic A* Library

The optimized implementation was decoupled from its original weighted-grid environment.

The search engine no longer depends on a specific robot, environment, coordinate representation or goal.

**Key changes:**

- Template-based state representation.
- Header-only architecture.
- Configurable state hashing.
- Callable successor, heuristic and goal functions.
- Separation between problem definition and search algorithm.

**Measured speedup over V1: 211.85× on a 500 × 500 grid.**

---

## Architecture

The generic implementation separates the search algorithm from the definition of the problem.

```mermaid
flowchart TD
    A["Problem Definition"]

    A --> B["Initial State"]
    A --> C["Successor Function"]
    A --> D["Heuristic Function"]
    A --> E["Goal Condition"]

    B --> F["Generic A* Engine"]
    C --> F
    D --> F
    E --> F

    F --> G["Priority Queue"]
    F --> H["Open Hash Map"]
    F --> I["Closed Hash Map"]

    G --> J["Search Result"]
    H --> J
    I --> J

    J --> K["Solution Path"]
    J --> L["Total Cost"]
    J --> M["Performance Stats"]
```

The engine evaluates states using the standard A* evaluation function:

$$
f(n) = g(n) + h(n)
$$

Where:

- `g(n)` is the accumulated cost from the initial state.
- `h(n)` is the estimated remaining cost.
- `f(n)` is the evaluation cost used to prioritize nodes.

### Internal Data Structures

| Structure | Implementation | Responsibility |
| :--- | :--- | :--- |
| Open queue | `std::priority_queue` | Select the most promising node |
| Open lookup | `std::unordered_map` | Track discovered states |
| Closed lookup | `std::unordered_map` | Track expanded states |
| Search node | `SearchNode<State>` | Store state, costs and parent |
| Transition | `Transition<State>` | Represent a reachable state and its cost |
| Search result | `SearchResult<State>` | Return the solution and statistics |

### Lazy Deletion

A priority queue did not provide an efficient decrease-key operation, so when a cheaper path to an existing open state is discovered, an improved node is inserted into the priority queue and its corresponding hash-map entry is updated.

Obsolete entries are then discarded when they reach the top of the queue.

### Reopening States

If a cheaper path to a previously expanded state is discovered, the state is then removed from the closed set and inserted back into the open set.

This allows the implementation to handle admissible but inconsistent heuristics.

---

## Complexity Analysis

| Operation | V1 — Vector | V2 — Hash | V3 — Heap | V4 — Generic |
| :--- | :---: | :---: | :---: | :---: |
| Best queue entry lookup | O(n) | O(n) | O(1) | O(1) |
| Remove selected queue entry | O(n) | O(n) | O(log n) | O(log n) |
| Open state lookup | O(n) | O(n) | O(1)* | O(1)* |
| Closed state lookup | O(n) | O(1)* | O(1)* | O(1)* |
| Closed state removal | O(n) | O(1)* | O(1)* | O(1)* |
| Parent lookup | O(n) | O(1)* | O(1)* | O(1)* |
| Open node insertion | O(1)** | O(1)** | O(log n) | O(log n) |
| Generic states | No | No | No | Yes |
| Configurable heuristic | No | No | No | Yes |
| Configurable transitions | No | No | No | Yes |
| Configurable goal | No | No | No | Yes |
| Header-only library | No | No | No | Yes |

\* Average hash-table complexity.

\** Average vector insertion complexity.

Here, `n` denotes the size of the relevant container. Heap operations are measured per queue entry.

The table describes individual data structure operations rather than the overall complexity of A*, which would also depend on the state space, branching factor, heuristic quality and the cost of hashing and copying states.

---

## Performance Benchmarks

The four implementations were evaluated using reproducibly generated weighted-grid environments of increasing size.

### Execution Time

![Execution Time Comparison](benchmarks/plots/execution_time.svg)

Median search execution time (in milliseconds):

| Grid | V1 — Vector | V2 — Hash | V3 — Heap | V4 — Generic | V1 → V4 |
| :--- | ---: | ---: | ---: | ---: | ---: |
| 10 × 10 | 0.056 | 0.069 | 0.066 | 0.063 | 0.89× |
| 50 × 50 | 6.414 | 2.317 | 2.273 | 2.132 | 3.01× |
| 100 × 100 | 85.495 | 13.563 | 10.123 | 10.941 | 7.81× |
| 250 × 250 | 2,827.610 | 191.529 | 74.205 | 62.377 | 45.33× |
| 500 × 500 | 89,451.300 | 1,678.790 | 507.577 | 422.236 | **211.85×** |
| 1000 × 1000 | Timeout | 15,936.900 | 5,476.060 | 3,473.580 | N/A |

The original implementation far exceeded the timeout on the largest environment. For this reason, an exact speedup could not be calculated for that environment.

### Peak Process Memory

![Peak Process Memory Comparison](benchmarks/plots/peak_memory.svg)

Maximum observed peak resident memory across completed benchmark repetitions, expressed in MiB:

| Grid | V1 — Vector | V2 — Hash | V3 — Heap | V4 — Generic |
| :--- | ---: | ---: | ---: | ---: |
| 10 × 10 | 3.88 | 3.88 | 3.88 | 3.88 |
| 50 × 50 | 3.88 | 4.13 | 4.13 | 4.13 |
| 100 × 100 | 4.13 | 4.63 | 4.75 | 4.63 |
| 250 × 250 | 5.69 | 7.59 | 8.43 | 7.64 |
| 500 × 500 | 12.45 | 19.86 | 22.78 | 19.96 |
| 1000 × 1000 | N/A | 71.12 | 82.26 | 71.34 |

The results demonstrate a trade-off between execution time and memory consumption.

This is due to the fact that both hash maps and priority queues require additional memory, compared with vectors, but provide substantial performance improvements on larger environments.

V4 also reduced peak process memory by approximately 13.27% compared with V3 on the largest environment.

The missing V1 measurement corresponds to the benchmark timeout.

### Search Behavior Validation

The implementations produced identical search statistics and solution costs for environments where they completed execution.

| Grid | Expanded Nodes | Generated Nodes | Peak Open Size | Solution Cost |
| :--- | ---: | ---: | ---: | ---: |
| 10 × 10 | 70 | 233 | 17 | 60 |
| 50 × 50 | 1,875 | 6,073 | 143 | 289 |
| 100 × 100 | 7,942 | 25,276 | 303 | 583 |
| 250 × 250 | 47,299 | 151,563 | 730 | 1,380 |
| 500 × 500 | 189,051 | 605,216 | 1,693 | 2,735 |
| 1000 × 1000 | 782,362 | 2,509,077 | 3,263 | 5,522 |

This confirms that the measured performance improvements were achieved without reducing the search workload or changing the resulting solution costs on these benchmark environments.

### Performance Observations

- The change from linear systems to hash-based structures substantially reduced the cost of searching previously expanded states.
- Priority queues improved the efficiency of selecting the next node.
- The generic implementation introduced no systematic performance regression across the tested environments.
- Larger environments benefited more significantly from the optimized data structures.
- For very small environments, the overhead of advanced data structures can outweigh their benefits.

The observed differences between V3 and V4 may involve compiler optimization, node representation, memory allocation and changes to successor processing. Their individual contributions have not been isolated through profiling.

---

## Installation

### Requirements

- C++23-compatible compiler.
- GNU Make.
- Git.
- Python 3 for benchmark generation and visualization.

Python dependencies are only required for the benchmarking tools, not for the C++ library.

### Clone the Repository

```bash
git clone https://github.com/PabloMoredaCE/A-star-pathfinding.git
```

### Build

```bash
make
```

The executable is generated at:

```text
build/astar
```

### Clean and Rebuild

```bash
make clean
make rebuild
```

### Integrate the Library into Another Project

As a header-only library, no separate compilation or linking is required.

Add the `include/` directory to your compiler's include path and include:

```cpp
#include <astar/astar.h>
```

For example:

```bash
g++ -std=c++23 -O3 -Iinclude main.cpp -o main
```

Alternatively, the repository can be included as a Git submodule:

```bash
git submodule add \
  https://github.com/PabloMoredaCE/A-star-pathfinding.git \
  external/A-star-pathfinding
```

Then compile using:

```bash
g++ -std=c++23 -O3 \
  -Iexternal/A-star-pathfinding/include \
  main.cpp -o main
```

---

## Usage

### Weighted-Grid Application

The repository includes the original weighted-grid pathfinding problem as an example application of the generic search library.

```bash
./build/astar <input_file> <search_output> <path_output>
```

The application loads a grid, identifies the initial and destination positions, executes A* and outputs the resulting path and performance statistics.

### Environment Representation

| Value | Meaning |
| :---: | :--- |
| -1 | Obstacle |
| 0 | Initial position |
| 10 | Destination |
| Positive integers | Traversable cells, with the value representing their traversal cost |

The application uses a weighted Manhattan heuristic:
$$
h(n) = 2 \cdot (|x_n-x_g|+|y_n-y_g|)
$$

---

## Generic Library API

The search engine is defined as:

```cpp
template<typename State, typename Hash = std::hash<State>>
class AStar;
```

The main entry point is:

```cpp
search.run(
  initial_state,
  successors,
  heuristic,
  is_goal
);
```

### Problem Definition

| Parameter | Responsibility |
| :--- | :--- |
| `initial_state` | Initial configuration of the problem |
| `successors` | Generate reachable states and transition costs |
| `heuristic` | Estimate the remaining cost |
| `is_goal` | Determine whether a state satisfies the goal |

### Example

Find the minimum number of operations required to reach 10
from 0, allowing increments of 1 or 2.

```cpp
#include <astar/astar.h>
#include <vector>
#include <iostream>

int main() {
  astar::AStar<int> search;

  auto result = search.run(
    0,
    [](int state) {
      std::vector<astar::Transition<int>> next;

      if (state < 10) next.push_back({state + 1, 1});
      if (state <= 8) next.push_back({state + 2, 1});

      return next;
    },
    [](int state) { return (11 - state) / 2; },
    [](int state) { return state == 10; }
  );

  std::cout << result.total_cost << '\n';
}
```

Expected output: `5`

### Search Results

| Attribute | Description |
| :--- | :--- |
| `found` | Whether a solution was found |
| `path` | Sequence of states forming the solution |
| `total_cost` | Accumulated solution cost |
| `stats` | Search performance statistics |

### Performance Statistics

| Metric | Description |
| :--- | :--- |
| `expanded_nodes` | Expanded states, excluding the terminating goal |
| `generated_nodes` | Generated successor transitions |
| `peak_open_size` | Maximum number of active open states |
| `execution_time_ms` | Search time, including path reconstruction |

---

## Testing

The library passes 11 independent tests covering generic states,
weighted graphs, path reconstruction, unreachable goals, node
reopening, lazy deletion, stable tie-breaking and repeated searches.

See [test/astar_test.cpp](test/astar_test.cpp) for the complete test suite.

---

## Practical Application - Advent of Code

To demonstrate the reusability of the library, it was integrated into an independent Advent of Code 2026 project.

### Day 10 - Multi-Robot Navigation

Unlike the original single-robot weighted-grid problem, this problem requires finding a minimum-length sequence of broadcast movement instructions that simultaneously guides multiple robots into shelters.

Each broadcast applies the same direction to every robot. Robots blocked by an obstacle remain stationary.

The state representation changes from a single coordinate to a complete configuration of robots:

```cpp
using State = std::vector<std::pair<int, int>>;
```

The generic search engine remains unchanged.

### Problem Comparison

| Component | Original Application | Advent of Code |
| :--- | :--- | :--- |
| State | Single position | Multiple robot positions |
| Actions | Individual movement | Broadcast movement |
| Transition cost | Weighted terrain | One per instruction |
| Goal | Reach destination | All robots in shelters |
| Heuristic | Weighted Manhattan | Maximum individual distance |
| Search engine | Generic A* | Generic A* |

### Heuristic Optimization

Three heuristic strategies were evaluated:

| Heuristic | Description |
| :--- | :--- |
| H0 — Zero | Uniform-cost search |
| H1 — Manhattan | Maximum distance to the nearest shelter, ignoring obstacles |
| H2 — Shortest path | Maximum actual shortest-path distance to the nearest shelter |

The shortest-path heuristic uses multi-source BFS to precompute the distance from every reachable grid cell to its nearest shelter.

The maximum individual distance is used instead of the sum because robots move simultaneously.

$$
h(s) = \max_{1 \leq i \leq R} d(r_i, S)
$$

This provides an admissible and consistent lower bound for the number of remaining broadcast instructions under the problem's movement rules.

### Heuristic Performance

![Heuristic Execution Time](benchmarks/plots/heuristic_time.svg)

![Expanded States Comparison](benchmarks/plots/heuristic_expanded.svg)

Region 1 results:

| Metric | H0 — Zero | H1 — Manhattan | H2 — Shortest Path |
| :--- | ---: | ---: | ---: |
| Solution length | 31 | 31 | 31 |
| Expanded states | 260,220 | 64,336 | 8,982 |
| Generated states | 1,040,880 | 257,344 | 35,928 |
| Peak open size | 35,542 | 18,961 | 4,426 |
| Search time (ms) | 2,079.400 | 481.592 | 65.940 |

The shortest-path heuristic achieved:

- **31.53× measured search speedup.**
- **96.55% fewer expanded states.**
- **87.55% reduction in peak open size.**
- The same optimal solution length.

These are single-run measurements for Region 1. Search times exclude heuristic preprocessing.

### Complete Multi-Robot Results

Using the shortest-path heuristic:

| Region | Instructions | Expanded States | Search Time (ms) |
| :--- | ---: | ---: | ---: |
| 1 | 31 | 8,982 | 65.940 |
| 2 | 25 | 60,486 | 1,140.440 |
| 3 | 32 | 26,952 | 226.122 |
| 4 | 79 | 70,239 | 461.524 |
| 5 | 542 | 165,493 | 776.778 |
| **Total** | **709** | **332,152** | **2,670.804** |

All five regions were solved in approximately 2.67 seconds of internal search time.

This demonstrates the distinction between two forms of optimization:

- **Data structure optimization:** reducing the cost of processing states.
- **Heuristic optimization:** reducing the number of states that need to be processed.

Both applications use the same generic A* search engine.

---

## Benchmark Reproducibility

### Methodology

The weighted-grid benchmarks use:

- Grid sizes from 10 × 10 to 1000 × 1000.
- Deterministically generated environments.
- Fixed random seed of `42`.
- Randomly distributed obstacles and traversal costs.
- A guaranteed traversable route.
- Five executions per completed configuration.
- Median search execution time.
- Minimum and maximum execution times.
- Maximum observed peak resident memory.
- A 120-second wall-clock timeout per execution.

The benchmark additionally records:

- Expanded nodes.
- Generated nodes.
- Peak open size.
- Solution cost.

### Generate Benchmark Environments

```bash
python3 benchmarks/generate.py
```

### Run Benchmarks

```bash
make rebuild
python3 benchmarks/benchmark.py
```

### Historical Implementation Versions

The previous implementations are preserved using Git tags.

| Version | Git Tag |
| :--- | :--- |
| V1 — Vector baseline | `astar-baseline` |
| V2 — Hash lookup | `astar-hash` |
| V3 — Priority queue | `astar-heap` |
| V4 — Generic library | `astar-generic` |

When reproducing historical benchmarks, use the same compiler configuration, generated environments and benchmark script for every version.

### Generate Performance Graphs

Create a Python virtual environment:

```bash
python3 -m venv .venv
source .venv/bin/activate
```

Install the visualization dependencies:

```bash
pip install -r benchmarks/requirements.txt
```

Generate the graphs:

```bash
python3 benchmarks/plot.py
```

All visualizations are exported in PNG and SVG formats.

### Raw Benchmark Data

- [V1 — Baseline](benchmarks/baseline.csv)
- [V2 — Hash lookup](benchmarks/hash_lookup.csv)
- [V3 — Priority queue](benchmarks/priority_queue.csv)
- [V4 — Generic A*](benchmarks/generic_astar.csv)
- [Advent of Code heuristic comparison](benchmarks/heuristic_comparison.csv)

---

## Project Structure

```text
A-star-pathfinding/
├── include/
│   └── astar/
│       ├── astar.h
│       ├── search_node.h
│       ├── search_result.h
│       └── search_stats.h
├── src/
│   ├── main.cpp
│   ├── grid_problem.h
│   ├── environment.cpp
│   ├── environment.h
│   ├── robot.cpp
│   └── robot.h
├── test/
│   ├── astar_test.cpp
│   └── entorno1-eval.txt
├── benchmarks/
│   ├── generate.py
│   ├── benchmark.py
│   ├── plot.py
│   ├── requirements.txt
│   ├── baseline.csv
│   ├── hash_lookup.csv
│   ├── priority_queue.csv
│   ├── generic_astar.csv
│   ├── heuristic_comparison.csv
│   └── plots/
├── Makefile
├── .gitignore
└── README.md
```

The generic library is located in `include/astar/`, while the weighted-grid application is maintained separately in `src/`.

---


## Technologies

| Technology | Purpose |
| :--- | :--- |
| C++23 | Generic search library and application |
| C++ Standard Library | Containers, templates and algorithms |
| Python | Benchmark automation and visualization |
| Matplotlib | Performance graphs |
| NumPy | Numerical operations for visualization |
| GNU Make | Build and test automation |
| Git | Version control and implementation milestones |
| Linux | Development and benchmarking environment |

---

## Author

**Pablo Moreda**

Computer Engineering student at the University of La Laguna.

[GitHub](https://github.com/PabloMoredaCE)

---

*Developed as an exploration of algorithm design, performance engineering,
generic programming and reusable software architecture.*