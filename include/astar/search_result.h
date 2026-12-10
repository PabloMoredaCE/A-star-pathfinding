#pragma once

#include <vector>
#include "search_stats.h"

namespace astar {

template<typename State>
struct SearchResult {
  bool found{false};
  std::vector<State> path;
  int total_cost{0};
  SearchStats stats;
};

}