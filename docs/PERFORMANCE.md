# Performance Analysis

[Back to README](../README.md) | [Usage & API Reference](USAGE.md)

This document presents the experimental evaluation of the four A* implementations, including execution time, peak process memory, search behavior and heuristic effectiveness.

The objective is to quantify the impact of data structure optimization and architectural generalization while preserving solution quality.

## Table of Contents

- [Benchmark Methodology](#benchmark-methodology)
- [Execution Time](#execution-time)
- [Overall Speedup](#overall-speedup)
- [Peak Process Memory](#peak-process-memory)
- [Search Behavior Validation](#search-behavior-validation)
- [Performance Observations](#performance-observations)
- [Heuristic Analysis](#heuristic-analysis)
- [Benchmark Reproducibility](#benchmark-reproducibility)
- [Raw Benchmark Data](#raw-benchmark-data)

---

| Parameter | Configuration |
| :--- | :--- |
| Grid dimensions | 10, 50, 100, 250, 500, 1000 |
| Maximum environment size | 1,000,000 cells |
| Random seed | 42 |
| Implementation versions | 4 |
| Benchmark configurations | 24 |
| Executions per configuration | 5 |
| Total completed executions | 120 |
| Execution time metric | Median internal search time |
| Memory metric | Maximum observed peak resident process memory |
| Timeout | 120 seconds, extended for V1 on the largest environment |
| Language standard | C++23 |
| Optimization level | -O3 |

The generated environments contain randomly distributed obstacles and traversal costs, together with a guaranteed traversable route.

The same environments are used across all four implementations.


### Environment Generation

The benchmark generator uses the following distribution:

| Cell value | Probability |
| :---: | ---: |
| -1 | 20% |
| 2 | 40% |
| 5 | 25% |
| 8 | 15% |

The start and destination positions are located at opposite corners of the grid.

A traversable route is subsequently generated to guarantee that each benchmark environment has a solution. Therefore, the percentages above describe the initial random generation rather than the exact final cell distribution.

### Compiler Configuration

```text
-std=c++23 -Wall -Wextra -O3
```

### Metrics

| Metric | Definition |
| :--- | :--- |
| Expanded nodes | Number of states expanded, excluding the terminating goal |
| Generated nodes | Number of successor transitions generated |
| Peak open size | Maximum number of active open states |
| Median execution time | Median internal search time across five executions |
| Minimum execution time | Fastest recorded search time |
| Maximum execution time | Slowest recorded search time |
| Peak memory | Maximum recorded peak resident process memory |
| Solution cost | Accumulated cost of the resulting path |

Internal search time includes path reconstruction but excludes environment loading and final output.

Peak process memory is measured using GNU `time`, and includes the memory used by the entire process rather than only the search containers.

The active open size does not include obsolete heap entries introduced through lazy deletion.

---

## Execution Time

![Execution Time Comparison](../benchmarks/plots/execution_time.svg)

Median search execution time in milliseconds:

| Grid | V1 - Vector | V2 - Hash | V3 - Heap | V4 - Generic |
| :--- | ---: | ---: | ---: | ---: |
| 10 × 10 | 0.055826 | 0.069242 | 0.065685 | 0.062900 |
| 50 × 50 | 6.414030 | 2.317430 | 2.272950 | 2.131500 |
| 100 × 100 | 85.494900 | 13.563000 | 10.123400 | 10.940700 |
| 250 × 250 | 2,827.610 | 191.529 | 74.2047 | 62.3771 |
| 500 × 500 | 89,451.300 | 1,678.790 | 507.577 | 422.236 |
| 1000 × 1000 | 2,708,360.000 | 15,936.900 | 5,476.060 | 3,473.580 |

All four implementations successfully completed every benchmark environment.

On the largest environment, the original implementation required a median search time of approximately 45 minutes, whereas the final generic implementation completed the same search in approximately 3.47 seconds.


### Interpretation

The execution time measurements demonstrate that the benefits of the optimized data structures become increasingly significant as the environment grows.

On small environments, the overhead introduced by hashing and heap management can outweigh their benefits.

On larger environments, replacing linear searches with hash lookups and heap operations substantially reduces the cost of processing the search space.

---

## Overall Speedup

![Overall Speedup](../benchmarks/plots/speedup.svg)

Speedup is calculated as:

$$
S = \frac{T_{\text{baseline}}}{T_{\text{optimized}}}
$$

Where execution times correspond to the median of five completed executions.

| Grid | V1 → V2 | V1 → V3 | V1 → V4 |
| :--- | ---: | ---: | ---: |
| 10 × 10 | 0.81× | 0.85× | 0.89× |
| 50 × 50 | 2.77× | 2.82× | 3.01× |
| 100 × 100 | 6.30× | 8.44× | 7.81× |
| 250 × 250 | 14.76× | 38.11× | 45.33× |
| 500 × 500 | 53.28× | 176.23× | 211.85× |
| 1000 × 1000 | 169.94× | 494.58× | **779.70×** |

### Largest Measured Speedup

On the 1000 × 1000 environment:

| Version | Median Execution Time |
| :--- | ---: |
| V1 - Vector | 2708.360 s |
| V2 - Hash lookup | 15.9369 s |
| V3 - Priority queue | 5.47606 s |
| V4 - Generic A* | 3.47358 s |

The final implementation achieved a measured speedup of approximately **779.70×**, equivalent to a **99.87% reduction in execution time**.

These improvements were achieved without changing the resulting solution cost or measured search workload.

---

## Peak Process Memory

![Peak Process Memory Comparison](../benchmarks/plots/peak_memory.svg)

Maximum observed peak resident memory across completed benchmark repetitions, expressed in MiB:

| Grid | V1 - Vector | V2 - Hash | V3 - Heap | V4 - Generic |
| :--- | ---: | ---: | ---: | ---: |
| 10 × 10 | 3.88 | 3.88 | 3.88 | 3.88 |
| 50 × 50 | 3.88 | 4.13 | 4.13 | 4.13 |
| 100 × 100 | 4.13 | 4.63 | 4.75 | 4.63 |
| 250 × 250 | 5.69 | 7.59 | 8.43 | 7.64 |
| 500 × 500 | 12.45 | 19.86 | 22.78 | 19.96 |
| 1000 × 1000 | 39.10 | 71.12 | 82.26 | 71.34 |

The results demonstrate a trade-off between execution time and memory consumption.

Hash maps introduce additional storage overhead, while lazy deletion can retain obsolete entries inside the priority queue until they are removed.

However, these structures provide substantial improvements in search performance.

### V1 vs V4

On the largest environment, peak process memory increased from approximately 39.10 MiB to 71.34 MiB.

This represents an increase of approximately 82.46% in peak process memory, in exchange for a 779.70× search speedup and a 99.87% reduction in execution time.

The results illustrate the trade-off between memory consumption and computational efficiency.

### V3 vs V4

On the largest environment, the generic implementation reduced peak process memory from approximately 82.26 MiB to 71.34 MiB, representing a reduction of 13.27%.

---

## Search Behavior Validation

All four implementations produced identical search statistics and solution costs across all six benchmark environments.

| Grid | Expanded Nodes | Generated Nodes | Peak Open Size | Solution Cost |
| :--- | ---: | ---: | ---: | ---: |
| 10 × 10 | 70 | 233 | 17 | 60 |
| 50 × 50 | 1,875 | 6,073 | 143 | 289 |
| 100 × 100 | 7,942 | 25,276 | 303 | 583 |
| 250 × 250 | 47,299 | 151,563 | 730 | 1,380 |
| 500 × 500 | 189,051 | 605,216 | 1,693 | 2,735 |
| 1000 × 1000 | 782,362 | 2,509,077 | 3,263 | 5,522 |

On the largest environment, all four implementations expanded 782,362 nodes, generated 2,509,077 successor transitions and obtained an identical solution cost of 5,522.

Preserving these metrics was an important objective throughout the optimization process.

The performance improvements therefore reflect a reduction in the computational cost of processing states rather than a reduction in the number of expanded states.

---

## Performance Observations

### V1 → V2: Hash-Based Lookup

The transition from linear searches to hash-based closed state lookup substantially reduced the cost of checking previously expanded states and retrieving parent nodes.

The improvement was particularly significant on larger environments, where the closed set contains hundreds of thousands of states. On the largest environment, hash-based closed state lookup reduced median execution time from 2708.360 seconds to 15.9369 seconds, achieving a measured speedup of 169.94×.

### V2 → V3: Priority Queue

The replacement of the open vector with a binary heap removed the need to repeatedly scan the open set to identify its best node.

An auxiliary hash map provides efficient open state lookup, while lazy deletion avoids arbitrary heap removals.

On the largest environment, this implementation further reduced median execution time to 5.47606 seconds, achieving a 494.58× speedup over the original implementation.

### V3 → V4: Generic Programming

The primary objective of V4 was architectural generalization rather than additional algorithmic optimization.

Nevertheless, the benchmark measurements indicate that the generic implementation maintained comparable performance on smaller environments and improved execution time on most larger environments.

| Grid | Execution Time Change | Memory Change |
| :--- | ---: | ---: |
| 10 × 10 | -4.24% | 0.00% |
| 50 × 50 | -6.22% | 0.00% |
| 100 × 100 | +8.07% | -2.63% |
| 250 × 250 | -15.94% | -9.27% |
| 500 × 500 | -16.81% | -12.36% |
| 1000 × 1000 | -36.57% | -13.27% |

Negative values indicate reduced execution time or memory consumption.

Possible contributing factors include compiler optimization, node representation, memory allocation and changes to successor processing.

Their individual contributions have not been isolated through profiling. Generic programming itself should not be assumed to directly cause the measured performance improvements.

---

## Heuristic Analysis

### Advent of Code 2026 - Day 10

The generic search library was applied to a multi-robot navigation problem in an independent Advent of Code project.

This provides a different experimental perspective from the weighted-grid benchmarks.

While the previous optimizations primarily reduced the cost of processing states, heuristic optimization aims to reduce the number of states that need to be processed.

### Heuristic Strategies

Three strategies were evaluated:

| Heuristic | Description |
| :--- | :--- |
| H0 - Zero | Returns zero for every state |
| H1 - Manhattan | Maximum individual Manhattan distance to the nearest shelter |
| H2 - Shortest path | Maximum individual shortest-path distance to the nearest shelter |

All three strategies use the same generic A* search engine.

### Shortest-Path Heuristic

A multi-source BFS initializes all shelter positions with a distance of zero and propagates shortest-path distances throughout the traversable environment.

The resulting distance map is calculated once per region.

For each joint robot configuration, the heuristic is evaluated as:

$$
h(s) = \max_{1 \leq i \leq R} d(r_i, S)
$$

The maximum individual distance provides a lower bound for the number of remaining broadcast instructions.

Summing the individual distances would not generally be admissible because all robots can move simultaneously.

### Heuristic Complexity

Let:

- `R` be the number of robots.
- `S` be the number of shelters.
- `N` be the number of grid cells.

| Property | H0 | H1 - Manhattan | H2 - Shortest Path |
| :--- | :---: | :---: | :---: |
| Preprocessing | O(1) | O(N) | O(N) |
| Heuristic evaluation | O(1) | O(R × S) | O(R) |
| Additional memory | O(1) | O(S) | O(N) |
| Accounts for obstacles | No | No | Yes |
| Admissible | Yes | Yes | Yes |
| Consistent | Yes | Yes | Yes |

The shortest-path heuristic provides a lower bound at least as strong as Manhattan distance while reducing the evaluation cost compared with the direct Manhattan implementation.

### Execution Time Comparison

![Heuristic Execution Time](../benchmarks/plots/heuristic_time.svg)

### Expanded States Comparison

![Expanded States Comparison](../benchmarks/plots/heuristic_expanded.svg)

### Region 1 Results

| Metric | H0 - Zero | H1 - Manhattan | H2 - Shortest Path |
| :--- | ---: | ---: | ---: |
| Solution length | 31 | 31 | 31 |
| Expanded states | 260,220 | 64,336 | 8,982 |
| Generated states | 1,040,880 | 257,344 | 35,928 |
| Peak open size | 35,542 | 18,961 | 4,426 |
| Search time (ms) | 2,079.400 | 481.592 | 65.9404 |

Compared with the zero heuristic, the shortest-path heuristic achieved:

| Metric | Improvement |
| :--- | ---: |
| Search speedup | 31.53× |
| Execution time reduction | 96.83% |
| Expanded states reduction | 96.55% |
| Generated states reduction | 96.55% |
| Peak open size reduction | 87.55% |

The solution length remained unchanged at 31 broadcast instructions.

These are single-run measurements for Region 1. Internal search times exclude heuristic preprocessing.

### Complete Multi-Robot Results

Using the shortest-path heuristic:

| Region | Instructions | Expanded | Generated | Peak Open | Search Time (ms) |
| :--- | ---: | ---: | ---: | ---: | ---: |
| 1 | 31 | 8,982 | 35,928 | 4,426 | 65.940 |
| 2 | 25 | 60,486 | 241,944 | 86,679 | 1,140.440 |
| 3 | 32 | 26,952 | 107,808 | 15,566 | 226.122 |
| 4 | 79 | 70,239 | 280,956 | 12,625 | 461.524 |
| 5 | 542 | 165,493 | 661,972 | 3,891 | 776.778 |
| **Total** | **709** | **332,152** | **1,328,608** | **86,679*** | **2,670.804** |

\* Maximum peak open size across all regions.

All five regions were solved in approximately 2.67 seconds of internal search time.

Region 2 required more execution time than Region 5 despite expanding fewer states. This illustrates how execution time also depends on the complexity of state representations, hashing, copying and memory allocation.

The individual contributions of these factors have not been isolated.

### Experimental Limitations

The heuristic results represent a practical application of the library rather than a complete controlled benchmarking study.

Unlike the weighted-grid benchmarks, these measurements have not been repeated five times.

They also exclude preprocessing time and do not provide a direct comparison against the original standalone BFS implementation.

Consequently, the reported heuristic speedup refers specifically to the measured internal A* search time with different heuristic functions.

---

## Benchmark Reproducibility

### Generate Benchmark Environments

From the repository root:

```bash
python3 benchmarks/generate.py
```

### Run Benchmarks

```bash
make rebuild
python3 benchmarks/benchmark.py
```

The benchmark script executes the search implementation against each generated environment, records its performance statistics and exports the results to CSV.

When reproducing the V1 benchmark on the 1000 × 1000 environment, the default timeout must be increased to accommodate the execution time of the vector-based implementation.

All five repetitions must complete before calculating the median execution time.

Check the script's output filename before running benchmarks to avoid overwriting existing historical results.

### Historical Implementation Versions

The previous implementations are preserved using Git tags.

| Version | Git Tag |
| :--- | :--- |
| V1 - Vector baseline | `astar-baseline` |
| V2 - Hash lookup | `astar-hash` |
| V3 - Priority queue | `astar-heap` |
| V4 - Generic library | `astar-generic` |

When reproducing historical benchmarks, use the same compiler configuration, generated environments and benchmark script for every version.

Historical versions may need to be checked out separately while retaining a copy of the current benchmarking tools.

### Generate Performance Graphs

Create a Python virtual environment:

```bash
python3 -m venv .venv
source .venv/bin/activate
```

Install the required dependencies:

```bash
pip install -r benchmarks/requirements.txt
```

Generate the graphs:

```bash
python3 benchmarks/plot.py
```

The visualization script reads the benchmark CSV files and exports the following graphs in PNG and SVG formats:

```text
benchmarks/plots/
├── execution_time.png
├── execution_time.svg
├── peak_memory.png
├── peak_memory.svg
├── speedup.png
├── speedup.svg
├── heuristic_time.png
├── heuristic_time.svg
├── heuristic_expanded.png
└── heuristic_expanded.svg
```

---

## Raw Benchmark Data

| Dataset | File |
| :--- | :--- |
| V1 - Vector baseline | [baseline.csv](../benchmarks/baseline.csv) |
| V2 - Hash lookup | [hash_lookup.csv](../benchmarks/hash_lookup.csv) |
| V3 - Priority queue | [priority_queue.csv](../benchmarks/priority_queue.csv) |
| V4 - Generic A* | [generic_astar.csv](../benchmarks/generic_astar.csv) |
| Advent of Code heuristic comparison | [heuristic_comparison.csv](../benchmarks/heuristic_comparison.csv) |

### Benchmarking Tools

- [Environment generator](../benchmarks/generate.py)
- [Benchmark script](../benchmarks/benchmark.py)
- [Visualization script](../benchmarks/plot.py)

---

[Back to README](../README.md) | [Usage & API Reference](USAGE.md)