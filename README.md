# A* Pathfinding - High-Performance C++ Search Library

![Language](https://img.shields.io/badge/Language-C%2B%2B23-00599C?logo=cplusplus)
![Build](https://img.shields.io/badge/Build-Makefile-blue)
![Tests](https://img.shields.io/badge/Tests-11%20passing-brightgreen)
![Library](https://img.shields.io/badge/Library-Header--only-purple)
![Dependencies](https://img.shields.io/badge/Dependencies-STL-orange)

A high-performance A* search library written in modern C++.

Originally developed as a university pathfinding assignment, this project evolved into a study of algorithm optimization, data structures, performance engineering and generic programming.

Through four implementation stages, the original algorithm was optimized and transformed into a reusable search engine capable of solving different search problems without modifying its core implementation.

## Key Results

| Achievement | Result |
| :--- | ---: |
| Maximum measured speedup | **779.70×** |
| Execution time reduction | **99.87%** |
| Largest tested environment | **1,000,000 cells** |
| Baseline search time on a 1000 × 1000 grid | **45 min 8 s** |
| Optimized search time on a 1000 × 1000 grid | **3.47 s** |
| Independent library tests | **11 passed** |
| External C++ dependencies | **None** |

On a 1000 × 1000 weighted grid, median execution time decreased
from **45 minutes to 3.47 seconds**, while preserving the solution
cost, number of expanded nodes and number of generated nodes.

![Overall Speedup](benchmarks/plots/speedup.svg)

---

## Documentation

| Document | Description |
| :--- | :--- |
| [Performance Analysis](docs/PERFORMANCE.md) | Detailed execution time and memory benchmarks, heuristic analysis, experimental methodology and reproducibility. |
| [Usage & API Reference](docs/USAGE.md) | Installation, compilation, library integration, working examples, API documentation and testing. |

---

## Table of Contents

- [Features](#features)
- [Project Evolution](#project-evolution)
- [Architecture](#architecture)
- [Complexity Analysis](#complexity-analysis)
- [Performance Highlights](#performance-highlights)
- [Practical Application - Advent of Code](#practical-application--advent-of-code)
- [Project Structure](#project-structure)
- [Future Work](#future-work)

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
- Reopening of previously expanded states.
- Stable insertion-order tie-breaking.
- Automatic path reconstruction.
- Integrated performance statistics.
- Independent test suite.
- Reproducible benchmarks and automated visualizations.

The core search engine depends exclusively on the C++ Standard Library.

---

## Project Evolution

The project was developed through four implementation stages, each addressing a specific performance or architectural limitation.

### V1 - Vector-Based A*

The original implementation meant for my university assignment used vectors to represent both the open and closed sets.

Operations such as selecting the best node, checking whether a state had already been discovered and reconstructing the solution path required linear searches.

This implementation served as the performance baseline.

### V2 - Hash-Based Search

The closed set was replaced with an unordered map.

This improved the efficiency of previously expanded state lookups and parent retrieval during path reconstruction.

**Key changes:**

- Hash-based closed set.
- Custom position hashing.
- Average constant-time closed state lookup.

**Measured speedup over V1: 169.94× on a 1000 × 1000 grid.**

### V3 - Priority Queue and Hash Maps

The open vector was replaced with a binary heap and an auxiliary hash map.

Instead of repeatedly scanning the open set to find the node with the lowest evaluation cost, the priority queue maintains the ordering automatically.

**Key changes:**

- `std::priority_queue` for node selection.
- `std::unordered_map` for open and closed state lookups.
- Cached evaluation costs.
- Lazy deletion.
- Stable tie-breaking.
- Efficient reopening of improved states.

**Measured speedup over V1: 494.58× on a 1000 × 1000 grid.**

### V4 - Generic A* Library

The optimized implementation was decoupled from its original weighted-grid environment.

The search engine no longer depends on a specific robot, environment, coordinate representation or goal.

**Key changes:**

- Template-based state representation.
- Header-only architecture.
- Configurable state hashing.
- Callable successor, heuristic and goal functions.
- Self-contained search results.
- Separation between problem definition and search algorithm.

**Measured speedup over V1: 779.70× on a 1000 × 1000 grid.**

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
| Open lookup | `std::unordered_map` | Track active open states |
| Closed lookup | `std::unordered_map` | Track expanded states |
| Search node | `SearchNode<State>` | Store state, costs and parent |
| Transition | `Transition<State>` | Represent a reachable state and its cost |
| Search result | `SearchResult<State>` | Return the solution and statistics |

### Lazy Deletion

The standard priority queue does not provide an efficient decrease-key operation.

When a cheaper path to an existing open state is discovered, an improved node is inserted into the priority queue and its corresponding hash-map entry is updated.

Obsolete entries are then discarded when they reach the top of the queue, avoiding expensive arbitrary heap removals.

### Reopening States

If a cheaper path to a previously expanded state is discovered, the state is removed from the closed set and inserted back into the open set.

This allows the implementation to handle admissible but inconsistent heuristics.

---

## Complexity Analysis

| Operation | V1 - Vector | V2 - Hash | V3 - Heap | V4 - Generic |
| :--- | :---: | :---: | :---: | :---: |
| Best queue entry lookup | O(n) | O(n) | O(1) | O(1) |
| Remove selected queue entry | O(n) | O(n) | O(log n) | O(log n) |
| Open state lookup | O(n) | O(n) | O(1)* | O(1)* |
| Closed state lookup | O(n) | O(1)* | O(1)* | O(1)* |
| Closed state removal | O(n) | O(1)* | O(1)* | O(1)* |
| Parent lookup | O(n) | O(1)* | O(1)* | O(1)* |
| Open node insertion | O(1)** | O(1)** | O(log n)*** | O(log n)*** |
| Lazy deletion | No | No | Yes | Yes |
| Generic states | No | No | No | Yes |
| Configurable heuristic | No | No | No | Yes |
| Configurable transitions | No | No | No | Yes |
| Configurable goal | No | No | No | Yes |
| Header-only library | No | No | No | Yes |

\* Average hash-table complexity.

\** Amortized vector insertion complexity.

\*** Amortized insertion complexity with a vector-backed binary heap.

Here, `n` denotes the size of the relevant container. Heap operations are measured per queue entry, including obsolete entries introduced through lazy deletion.

The table describes individual data structure operations rather than the overall complexity of A*, which also depends on the state space, branching factor, heuristic quality and the cost of hashing and copying states.

---

## Performance Highlights

The four implementations were evaluated using reproducibly generated
weighted-grid environments ranging from 100 to 1,000,000 cells.

![Execution Time Comparison](benchmarks/plots/execution_time.svg)

| Environment | V1 - Vector | V4 - Generic | Speedup |
| :--- | ---: | ---: | ---: |
| 100 × 100 | 85.495 ms | 10.941 ms | 7.81× |
| 250 × 250 | 2.828 s | 62.377 ms | 45.33× |
| 500 × 500 | 89.451 s | 422.236 ms | 211.85× |
| 1000 × 1000 | 2708.360 s | 3.474 s | **779.70×** |

All four implementations produced identical solution costs,
expanded node counts, generated node counts and peak active
open sizes across all six benchmark environments.

While the optimized data structures introduced additional memory
overhead compared with the original implementation, they provided
substantial performance improvements on larger environments.

On the largest environment, peak process memory increased from
39.10 MiB in V1 to 71.34 MiB in V4, in exchange for a 99.87%
reduction in execution time.

The generic implementation also reduced peak process memory by
approximately 13.27% compared with V3 on the largest environment.

For the complete benchmark results, memory analysis, experimental
methodology, raw data and reproduction instructions, see the
[Performance Analysis](docs/PERFORMANCE.md).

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
| H0 - Zero | Uniform-cost search |
| H1 - Manhattan | Maximum individual Manhattan distance to the nearest shelter |
| H2 - Shortest path | Maximum individual shortest-path distance to the nearest shelter |

The shortest-path heuristic uses multi-source BFS to precompute the distance from every reachable grid cell to its nearest shelter, accounting for obstacles.

The maximum individual distance is used instead of the sum because robots move simultaneously.

$$
h(s) = \max_{1 \leq i \leq R} d(r_i, S)
$$

This provides an admissible and consistent lower bound for the number of remaining broadcast instructions under the problem's movement rules.

![Heuristic Execution Time](benchmarks/plots/heuristic_time.svg)

Compared with the zero heuristic, the shortest-path heuristic achieved:

- **31.53× measured search speedup.**
- **96.55% fewer expanded states.**
- **87.55% reduction in peak open size.**
- The same optimal solution length.

All five regions were solved in approximately **2.67 seconds of internal search time**.

These results demonstrate two fundamentally different forms of optimization:

- **Data structure optimization:** reducing the cost of processing states.
- **Heuristic optimization:** reducing the number of states that need to be processed.

Both applications use the same generic A* search engine.

The heuristic comparison uses single-run measurements for Region 1, excluding preprocessing time.

For the complete results, see the [Heuristic Analysis](docs/PERFORMANCE.md#heuristic-analysis).

---

## Project Structure

```text
A-star-pathfinding/
├── include/
│   └── astar/        # Generic header-only library
├── src/              # Weighted-grid application
├── test/             # Independent test suite
├── benchmarks/       # Benchmark scripts and raw data
│   └── plots/        # Automated visualizations
├── docs/
│   ├── PERFORMANCE.md
│   └── USAGE.md
├── Makefile
├── .gitignore
└── README.md
```

---

## Future Work

- Configurable cost types.
- C++ concepts for template constraints.
- Memory-efficient state representations.
- Custom memory allocators.
- Profiling and hardware performance counters.
- Additional property-based and randomized tests.
- Pairwise pattern database heuristics.
- Continuous integration and CMake support.

---

## Author

**Pablo Jesús Moreda Vega**

Computer Engineering student @ University of La Laguna.

[GitHub](https://github.com/PabloMoredaCE)

---

*Developed as an exploration of algorithm design, performance engineering,
generic programming and reusable software architecture.*