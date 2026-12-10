#pragma once

#include "search_node.h"
#include "search_stats.h"
#include "search_result.h"

#include <queue>
#include <vector>
#include <unordered_map>
#include <functional>
#include <algorithm>
#include <chrono>
#include <cstddef>
#include <optional>

namespace astar {

template<typename State, typename Hash = std::hash<State>>
class AStar {
 public:

  template<typename Successors, typename Heuristic, typename Goal>
  SearchResult<State> run(
    const State& initial_state,
    Successors successors,
    Heuristic heuristic,
    Goal is_goal
  ) {
    open_nodes_ = {};
    open_lookup_.clear();
    closed_nodes_.clear();

    insertion_counter_ = 0;

    SearchResult<State> result;

    auto start = std::chrono::steady_clock::now();

    Node initial{
      .state = initial_state,
      .cost = 0,
      .accCost = 0,
      .fCost = heuristic(initial_state),
      .parent = std::nullopt,
      .insertion_order = insertion_counter_++
    };

    open_nodes_.push(initial);
    open_lookup_.insert_or_assign(initial.state, initial);

    result.stats.peak_open_size = open_lookup_.size();

    while (!open_nodes_.empty()) {
      Node current = open_nodes_.top();
      open_nodes_.pop();

      auto open_it = open_lookup_.find(current.state);

      // Lazy deletion
      if (open_it == open_lookup_.end()) { continue; }

      if (current.accCost != open_it->second.accCost) { continue; }

      open_lookup_.erase(open_it);
      closed_nodes_.insert_or_assign(current.state, current);

      // Check goal condition
      if (is_goal(current.state)) {
        result.total_cost = current.accCost;

        result.found = reconstructPath(
          initial_state,
          current.state,
          result.path
        );

        break;
      }

      // Generate transitions
      auto transitions = successors(current.state);

      result.stats.expanded_nodes++;
      result.stats.generated_nodes += transitions.size();

      processSuccessors(current, transitions, heuristic);

      result.stats.peak_open_size = std::max(result.stats.peak_open_size, open_lookup_.size());
    }

    auto end = std::chrono::steady_clock::now();
    result.stats.execution_time_ms = std::chrono::duration<double, std::milli>(end - start).count();

    return result;
  }


 private:

  using Node = SearchNode<State>;

  using OpenQueue = std::priority_queue<Node, std::vector<Node>, NodeCompare<State>>;
  using NodeMap = std::unordered_map<State, Node, Hash>;

  OpenQueue open_nodes_;
  NodeMap open_lookup_;
  NodeMap closed_nodes_;

  std::size_t insertion_counter_{0};


  template<typename Heuristic>
  void processSuccessors(const Node& current, const std::vector<Transition<State>>& transitions, Heuristic& heuristic) {

    for (const auto& transition : transitions) {
      Node successor{
        .state = transition.state,
        .cost = transition.cost,
        .accCost = current.accCost + transition.cost,
        .fCost = current.accCost + transition.cost
                 + heuristic(transition.state),
        .parent = current.state,
        .insertion_order = 0
      };

      auto open_it = open_lookup_.find(successor.state);
      auto closed_it = closed_nodes_.find(successor.state);

      // Case 1: New state
      if (open_it == open_lookup_.end() && closed_it == closed_nodes_.end()) {
        successor.insertion_order = insertion_counter_++;

        open_nodes_.push(successor);
        open_lookup_.insert_or_assign(successor.state, successor);

        continue;
      }

      // Case 2: Already open
      if (open_it != open_lookup_.end()) {
        if (successor.accCost < open_it->second.accCost) {
          successor.insertion_order = open_it->second.insertion_order;

          open_nodes_.push(successor);
          open_lookup_.insert_or_assign(successor.state, successor);
        }

        continue;
      }

      // Case 3: Already closed
      if (closed_it != closed_nodes_.end()) {
        if (successor.accCost < closed_it->second.accCost) {
          successor.insertion_order = insertion_counter_++;

          open_nodes_.push(successor);
          open_lookup_.insert_or_assign(successor.state, successor);

          closed_nodes_.erase(closed_it);
        }
      }
    }
  }


  bool reconstructPath(const State& initial_state, const State& final_state, std::vector<State>& path) const {

    path.clear();
    State current = final_state;

    path.push_back(current);
    while (current != initial_state) {
      auto closed_it = closed_nodes_.find(current);
      auto open_it = open_lookup_.find(current);

      const Node* node = nullptr;

      if (closed_it != closed_nodes_.end()) {
        node = &closed_it->second;
      } else if (open_it != open_lookup_.end()) {
        node = &open_it->second;
      }

      if (node == nullptr || !node->parent.has_value()) {
        path.clear();
        return false;
      }

      current = *node->parent;
      path.push_back(current);
    }

    std::reverse(path.begin(), path.end());

    return true;
  }
};
}