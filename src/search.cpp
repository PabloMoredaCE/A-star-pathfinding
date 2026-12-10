#include "search.h"

#include <cstdlib>
#include <vector>
#include <stdexcept>
#include <algorithm>
#include <iostream>
#include <chrono>

/**
 * @file search.cpp
 * @brief Implementacion del algoritmo de busqeuda A*
 */

int Search::heuristicCal(const Node& actual_nd, const Node& final_nd) const {
      if (actual_nd.position == final_nd.position) { return 0; }
      int row = std::abs(final_nd.position.first - actual_nd.position.first);
      int col = std::abs(final_nd.position.second - actual_nd.position.second);
      return 2*(row + col);
    }

int Search::evaluationCal(const Node& actual_nd, const Node& final_nd) const {
  return actual_nd.accCost + heuristicCal(actual_nd, final_nd);
}


std::vector<Node> Search::expandNode(const Node& current, const Node& final_nd, Robot& robot, const Environment& environment) {
  std::vector<Node> successors;

  //Move up
  robot.setPos(current.position);
  robot.moveUp(environment);

  std::pair<int, int> new_pos = robot.getPos();

  if (new_pos != current.position) {
    Node successor;
    successor.position = new_pos;
    if (new_pos == final_nd.position) {
      successor.cost = 2;
    } else {
      successor.cost = environment.GetCell(new_pos.first, new_pos.second);
    }

    successor.accCost = current.accCost + successor.cost;
    successor.parent_pos = current.position;
    successor.has_parent = true;
    successors.push_back(successor);
  }

  // Move down
  robot.setPos(current.position);
  robot.moveDown(environment);

  new_pos = robot.getPos();

  if (new_pos != current.position) {
    Node successor;
    successor.position = new_pos;
    if (new_pos == final_nd.position) {
      successor.cost = 2;
    } else {
      successor.cost = environment.GetCell(new_pos.first, new_pos.second);
    }

    successor.accCost = current.accCost + successor.cost;
    successor.parent_pos = current.position;
    successor.has_parent = true;
    successors.push_back(successor);
  }

  // Move left
  robot.setPos(current.position);
  robot.moveLeft(environment);

  new_pos = robot.getPos();

  if (new_pos != current.position) {
    Node successor;
    successor.position = new_pos;
    if (new_pos == final_nd.position) {
      successor.cost = 2;
    } else {
      successor.cost = environment.GetCell(new_pos.first, new_pos.second);
    }

    successor.accCost = current.accCost + successor.cost;
    successor.parent_pos = current.position;
    successor.has_parent = true;
    successors.push_back(successor);
  }

  // Move right
  robot.setPos(current.position);
  robot.moveRight(environment);

  new_pos = robot.getPos();

  if (new_pos != current.position) {
    Node successor;
    successor.position = new_pos;
    if (new_pos == final_nd.position) {
      successor.cost = 2;
    } else {
      successor.cost = environment.GetCell(new_pos.first, new_pos.second);
    }

    successor.accCost = current.accCost + successor.cost;
    successor.parent_pos = current.position;
    successor.has_parent = true;
    successors.push_back(successor);
  }

  for (Node& successor : successors) {
    successor.fCost = evaluationCal(successor, final_nd);
  }

  return successors;
}


void Search::sucessorsP(const std::vector<Node>& sucessors) {
  for(Node sucessor : sucessors) {

    auto open_index = open_lookup_.find(sucessor.position);
    auto closed_index = closed_nodes_.find(sucessor.position);

    if(open_index == open_lookup_.end() && closed_index == closed_nodes_.end()) {
      sucessor.insertion_order = insertion_counter_++;

      open_nodes_.push(sucessor);
      open_lookup_.insert_or_assign(sucessor.position, sucessor);
      continue;
    }

    if(open_index != open_lookup_.end()) {
      if(sucessor.accCost < open_index->second.accCost) {
        sucessor.insertion_order = open_index->second.insertion_order;

        open_nodes_.push(sucessor);
        open_lookup_.insert_or_assign(sucessor.position, sucessor);
      }
      continue;
    }

    if(closed_index != closed_nodes_.end()) {
      if(sucessor.accCost < closed_index->second.accCost) {
        sucessor.insertion_order = insertion_counter_++;
        
        open_nodes_.push(sucessor);
        open_lookup_.insert_or_assign(sucessor.position, sucessor);
        
        closed_nodes_.erase(closed_index);
      }
    }
  }
}

bool Search::reconstructPath(const Node& initial_nd, const Node& final_nd) {
  path_.clear();

  std::pair<int,int> current = final_nd.position;
  path_.push_back(current);

  while(current != initial_nd.position) {
    auto index = closed_nodes_.find(current);
    if(index == closed_nodes_.end()) { 
      std::cerr << "Error: nodo no encontrado\n";
      return false; 
    }

    const Node& node = index->second;

    if(!node.has_parent) { 
      std::cerr << "Error: nodo sin padre: (" << node.position.first + 1 
      << "," << node.position.second + 1 << ")\n";
      return false; 
    }

    current = node.parent_pos;
    path_.push_back(current);
  }

  std::reverse(path_.begin(), path_.end());

  return true;
}


void Search::printIter(std::ostream& os, int iteration) const {
  os << "Iteracion " << iteration << '\n';
  os << "---------------------\n";

  os << "Abiertos = ";
  bool first = true;
  for (const auto& [position, node] : open_lookup_) {
    if (!first) { os << ", "; }

    os << '(' << position.first + 1
      << ',' << position.second + 1 << ')';

    first = false;

  }

  os << '\n';
  os << "Cerrados = ";
  first = true;

  for (const auto& [position, node] : closed_nodes_) {
    if (!first) { os << ", "; }

    os << '(' << position.first + 1
      << ',' << position.second + 1 << ')';

    first = false;
  }

  os << '\n';
  os << "---------------------\n";
}

void Search::printPath(std::ostream& os) const {
  os << "Camino: ";
  for(std::size_t i = 0; i < path_.size(); i++) {
    os << '('
       << path_[i].first + 1
       << ','
       << path_[i].second + 1
       << ')';

    if(i + 1 < path_.size()) {
      os << " -> ";
    }
  }
  
  os << '\n';

  os << "Coste: " << total_cost_ << '\n';
}


bool Search::run(const Node& initial_nd, const Node& final_nd, Robot& robot, 
  const Environment& environment, std::ostream& terminal, std::ostream& file, bool prints) {
  
  open_nodes_ = {};
  open_lookup_.clear();
  closed_nodes_.clear();
  path_.clear();
  stats_ = {};
  
  auto start = std::chrono::steady_clock::now();

  total_cost_ = 0;
  insertion_counter_ = 0;
  
  Node initial = initial_nd;
  initial.fCost = evaluationCal(initial, final_nd);
  initial.insertion_order = insertion_counter_++;

  open_nodes_.push(initial);
  open_lookup_.insert_or_assign(initial.position, initial);


  stats_.peak_open_size = std::max(stats_.peak_open_size, open_lookup_.size());
  int iteration = 0;

  while(!open_nodes_.empty()) {
    if(prints) {
      printIter(terminal, iteration);
      printIter(file, iteration);
    }

    Node current = open_nodes_.top();
    open_nodes_.pop();
    auto open_it = open_lookup_.find(current.position);

    if (open_it == open_lookup_.end()) { continue; }
    if (current.accCost != open_it->second.accCost) { continue; }

    open_lookup_.erase(open_it);

    closed_nodes_.insert_or_assign(current.position, current);

    if(current.position == final_nd.position) {
      total_cost_ = current.accCost;

      bool reconstructed = reconstructPath(initial_nd, current);

      auto end = std::chrono::steady_clock::now();

      stats_.execution_time_ms = std::chrono::duration<double, std::milli>(end - start).count();

      if (!reconstructed) { return false; }
      
      printPath(terminal);
      printPath(file);

      return true;
    }

    std::vector<Node> sucessors = expandNode(current, final_nd, robot, environment);
    stats_.expanded_nodes++;
    sucessorsP(sucessors);
    stats_.generated_nodes += sucessors.size();
    ++iteration;
    stats_.peak_open_size = std::max(stats_.peak_open_size, open_lookup_.size());
  }

  auto end = std::chrono::steady_clock::now();

  stats_.execution_time_ms = std::chrono::duration<double, std::milli>(end - start).count();

  terminal << "No se encontro ningun camino\n";
  file << "No se encontro ningun camino\n";

  return false;
      
}