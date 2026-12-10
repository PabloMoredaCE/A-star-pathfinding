#pragma once

#include "environment.h"
#include "robot.h"

#include <astar/astar.h>

#include <vector>
#include <utility>
#include <functional>
#include <cstddef>
#include <cstdlib>

using Position = std::pair<int, int>;


struct PositionHash {

  std::size_t operator()(const Position& position) const noexcept {

    const auto h1 = std::hash<int>{}(position.first);
    const auto h2 = std::hash<int>{}(position.second);

    return h1 ^ (h2 + 0x9e3779b9 + (h1 << 6) + (h1 >> 2));
  }
};


class GridProblem {
 public:

  GridProblem(const Environment& environment, Robot& robot, const Position& destination)
    : environment_(environment),
      robot_(robot),
      destination_(destination) {}


  std::vector<astar::Transition<Position>>
  successors(const Position& current) {

    std::vector<astar::Transition<Position>> transitions;

    auto add_transition = [&]() {

      Position new_pos = robot_.getPos();

      if (new_pos == current) { return; }

      int cost;

      if (new_pos == destination_) {
        cost = 2;
      } else {
        cost = environment_.GetCell(new_pos.first, new_pos.second);
      }

      transitions.push_back({.state = new_pos, .cost = cost});
    };

    // Move up
    robot_.setPos(current);
    robot_.moveUp(environment_);
    add_transition();

    // Move down
    robot_.setPos(current);
    robot_.moveDown(environment_);
    add_transition();

    // Move left
    robot_.setPos(current);
    robot_.moveLeft(environment_);
    add_transition();

    // Move right
    robot_.setPos(current);
    robot_.moveRight(environment_);
    add_transition();

    return transitions;
  }


  int heuristic(const Position& current) const {

    int row = std::abs(destination_.first - current.first);
    int col = std::abs(destination_.second - current.second);

    return 2 * (row + col);
  }


  bool isGoal(const Position& current) const {
    return current == destination_;
  }


 private:
  const Environment& environment_;
  Robot& robot_;
  Position destination_;
};