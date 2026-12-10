#include "environment.h"
#include "robot.h"
#include "grid_problem.h"

#include <astar/astar.h>

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <utility>
#include <vector>


int main(int argc, char* argv[]) {
  if (argc != 4) {
    std::cerr << "Uso: " << argv[0] 
    << " <fichero_entrada>" << " <salida_busqueda>" << " <salida_mapa>\n";
    return 1;
  }

  std::ifstream input{argv[1]};

  if (!input) {
    std::cerr << "No se pudo abrir el archivo\n";
    return 1;
  }

  std::string line;
  std::vector<std::vector<int>> grid;

  Position rob_pos;
  Position destination;

  while (std::getline(input, line)) {

    std::istringstream row{line};
    std::vector<int> actual_row;

    int value;
    while (row >> value) {
      if (value == 0) {
        rob_pos.first = static_cast<int>(grid.size());
        rob_pos.second = static_cast<int>(actual_row.size());
      }

      if (value == 10) {
        destination.first = static_cast<int>(grid.size());
        destination.second = static_cast<int>(actual_row.size());
      }

      actual_row.push_back(value);
    }

    grid.push_back(actual_row);
  }

  Environment environment(grid);
  Robot robot(rob_pos);

  std::ofstream search_out{argv[2]};
  std::ofstream path_out{argv[3]};

  if (!search_out) {
    std::cerr << "No se pudo crear el archivo de busqueda\n";
    return 1;
  }

  if (!path_out) {
    std::cerr << "No se pudo crear el archivo del camino\n";
    return 1;
  }

  // Define the problem
  GridProblem problem(environment, robot, destination);

  // Initialize generic A*
  astar::AStar<Position, PositionHash> search;

  // Execute the search
  auto result = search.run(rob_pos,
    [&](const Position& state) {
      return problem.successors(state);
    },

    [&](const Position& state) {
      return problem.heuristic(state);
    },

    [&](const Position& state) {
      return problem.isGoal(state);
    }
  );

  // Print solution
  if (result.found) {
    auto print_path = [&](std::ostream& os) {
      os << "Camino: ";

      for (std::size_t i = 0; i < result.path.size(); ++i) {
        os << '(' << result.path[i].first + 1
           << ',' << result.path[i].second + 1 << ')';

        if (i + 1 < result.path.size()) { os << " -> "; }
      }

      os << '\n';
      os << "Coste: " << result.total_cost << '\n';
    };

    print_path(std::cout);
    print_path(search_out);
    environment.printPath(path_out, result.path);
  } else {
    std::cout << "No se encontro ningun camino\n";
    search_out << "No se encontro ningun camino\n";
    path_out << "No se encontro ningun camino\n";
  }

  // Performance statistics
  const auto& stats = result.stats;
  std::cout << "\nSearch statistics\n";
  std::cout << "-------------------------\n";
  std::cout << "Expanded nodes: " << stats.expanded_nodes << '\n';
  std::cout << "Generated nodes: " << stats.generated_nodes << '\n';
  std::cout << "Peak open size: " << stats.peak_open_size << '\n';
  std::cout << "Execution time: " << stats.execution_time_ms << " ms\n";
  std::cout << "Total cost: " << result.total_cost << '\n';

  return result.found ? 0 : 1;
}