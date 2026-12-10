#pragma once

#include <cstddef>

namespace astar {

struct SearchStats {
  std::size_t expanded_nodes{0};
  std::size_t generated_nodes{0};
  std::size_t peak_open_size{0};

  double execution_time_ms{0.0};
};

}