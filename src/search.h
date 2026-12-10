#ifndef SEARCH_H
#define SEARCH_H

#include "node.h"
#include "environment.h"
#include "robot.h"

#include <cstdlib>
#include <vector>
#include <iostream>
#include <sstream>
#include <unordered_map>
#include <functional>
#include <cstddef>
#include <utility>
#include <queue>


/**
 * @brief Struct to measure performance
 */
struct SearchStats {
  std::size_t expanded_nodes{0};
  std::size_t generated_nodes{0};
  std::size_t peak_open_size{0};
  double execution_time_ms{0.0};
};

/**
 * @brief Hash struct for the nodes (getting O(1))
 */
struct PositionHash {
  std::size_t operator()(const std::pair<int, int>& pos) const noexcept {
    const auto h1 = std::hash<int>{}(pos.first);
    const auto h2 = std::hash<int>{}(pos.second);

    return h1 ^ (h2 + 0x9e3779b9 + (h1 << 6) + (h1 >> 2));
  }
};

/**
 * @brief Priority queue to compare nodes
 */
struct NodeCompare {
  bool operator()(const Node& a, const Node& b) const noexcept {
    if (a.fCost != b.fCost) { return a.fCost > b.fCost; }

    return a.insertion_order > b.insertion_order;
  }
};

/**
 * @brief Implementacion del algoritmo de busqueda A*
 * La clase gestiona listas de nodos abiertos y cerrados,
 * evalua los nodos mediante la funcion dada y reconstruye 
 * el camino de coste minimo al alcanzar el destino
 */
class Search{
  public:

    /**
     * @brief Ejecucion de la busqueda A*
     * 
     * @param initial_nd Nodo inicial
     * @param final_nd Nodo final
     * @param robot Robot que genera las posiciones sucesoras
     * @param environment Entorno donde se hace la busqueda
     * @param temrinal Flujo utilizado para mostrar la info por pantalla
     * @param file Flujo utilizado para guardar la info de busqueda
     * 
     * @return true si se encuentra un camino, false si no
     */
    bool run(const Node& initial_nd, const Node& final_nd, Robot& robot, 
      const Environment& environment, std::ostream& terminal, std::ostream& file, bool prints = true);

    /**
     * @brief Devuelve el camino solucion
     * @return Referencia a la secuencia del camino solucion
     */
    const std::vector<std::pair<int,int>>& getPath() const { return path_;} 
    
    
    /*void addOpen(const Node& nd) {
      open_nodes_.push_back(nd);
    }*/

    /*void addPath(const Node& nd) {
      path_nodes_.push_back(nd);
    }
    */

    /**
     * @brief Returns the performance of the algorithm
     * @return stats_
     */
    const SearchStats& getStats() const {
      return stats_;
    }

    /**
     * @brief Calcula el valor de la funcion heuristica h(n)
     * 
     * @param actual_nd Nodo evaluado
     * @param final_nd Nodo destino
     * @return Valor de la funcion heuristica
     */
    int heuristicCal(const Node& actual_nd, const Node& final_nd) const;

    /**
     * @brief Calcula el valor de la funcion de evaluacion A*
     * f(n) = g(n) + h(n)
     * @param actual_nd Nodo evaluado
     * @param final_nd Nodo destino
     * @return Valor de la funcion evaluacion f(n)
     */
    int evaluationCal(const Node& actual_nd, const Node& final_nd) const;


    /**
     * @brief Devuelve el coste total de la solucion
     * @return Coste acumulado total del camino
     */
    int getTotalCost() const { return total_cost_; }

  private:
    std::priority_queue<Node, std::vector<Node>, NodeCompare > open_nodes_;
    std::unordered_map<std::pair<int, int>, Node, PositionHash > open_lookup_;

    std::unordered_map<std::pair<int, int>, Node, PositionHash> closed_nodes_;
    
    std::vector<std::pair<int,int>> path_;
    int total_cost_{0};

    SearchStats stats_;
    std::size_t insertion_counter_{0};


    /**
     * @brief Obtener el mejor nodo de la lista de abiertos (menor f(n))
     * @param final_nd Nodo destino
     * @return Indice del mejor nodo de la lista de abiertos
     */
    std::size_t getBestOpenIndex(const Node& final_nd) const;

    /**
     * @brief Genera los sucesores de un nodo
     * 
     * @param current Nodo actual
     * @param final_nd Nodo destino
     * @param robot Robot utilizado para realizar los movimientos
     * @param environment Entorno que contiene la informacion del mapa
     * 
     * @return Vector que contiene todos los nodos sucesores validos
     */
    std::vector<Node> expandNode(const Node& current, const Node& final_nd, Robot& robot, const Environment& environment);

    /**
     * @brief Busca una posicion en el vector de nodos
     * @param nodes Vector de nodos
     * @param position Posicion a buscar
     * @return Indice del nodo si se encuentra, -1 si no
     */
    int findNode(const std::vector<Node>& nodes, const std::pair<int, int>& position) const;


    /**
     * @brief Procesado de los sucesores
     * @param sucessors Nodos sucesores
     */
    void sucessorsP(const std::vector<Node>& successors);

    /**
     * @brief Reconstruccion del camino de destino a origen
     * @param initial_nd Nodo inicial
     * @param final_nd Nodo destino
     * 
     * @return true si el camino se reconstruye, false si no
     */
    bool reconstructPath(const Node& initial_nd, const Node& final_nd);

    /**
     * @brief Imprime las listas de nodos abiertos y cerrados
     * @param os Flujo de salida
     * @param iteration Iteracion actual
     */
    void printIter(std::ostream& os, int iteration) const;

    /**
     * @brief Imprime el camino solucion y su coste total
     * @param os Flujo de salida
     */
    void printPath(std::ostream& os) const;

};

#endif