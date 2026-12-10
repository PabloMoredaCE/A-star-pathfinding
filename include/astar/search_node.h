#pragma once

#include <cstddef>
#include <optional>

namespace astar {

template<typename State>
struct SearchNode {
  State state;

  int cost{0};
  int accCost{0};
  int fCost{0};

  std::optional<State> parent;

  std::size_t insertion_order{0};
};


template<typename State>
struct Transition {
  State state;
  int cost;
};


template<typename State>
struct NodeCompare {
  bool operator()(const SearchNode<State>& a, const SearchNode<State>& b) const noexcept {
    if (a.fCost != b.fCost) { return a.fCost > b.fCost; }

    return a.insertion_order > b.insertion_order;
  }
};

}