#pragma once
#include <vector>

#include "../s21_graph/s21_graph.h"

struct TsmResult {
  std::vector<int>
      vertices;  // массив с искомым маршрутом (с порядком обхода вершин).
                 // Вместо int* можно использовать std::vector<int>
  double distance;  // длина этого маршрута
};

class GraphAlgorithms {
 public:
  static std::vector<int> DepthFirstSearch(Graph &graph, int start_vertex);
  static std::vector<int> BreadthFirstSearch(Graph &graph, int start_vertex);
  static int GetShortestPathBetweenVertices(Graph &graph, int vertex1,
                                            int vertex2);
  static std::vector<std::vector<int>> GetShortestPathsBetweenAllVertices(
      Graph &graph);
  static std::vector<std::vector<int>> GetLeastSpanningTree(Graph &graph);
  static TsmResult SolveTravelingSalesmanProblem(Graph &graph);

 private:
  static double CalculateRouteLength(const Graph &graph,
                                     const std::vector<int> &route);
  static int SelectNextCity(int current_city, const std::vector<bool> &visited,
                            const std::vector<std::vector<double>> &pheromones,
                            const std::vector<std::vector<double>> &heuristic,
                            double alpha, double beta);
  static std::vector<int> ConstructAntRoute(
      const Graph &graph, int start_city,
      const std::vector<std::vector<double>> &pheromones,
      const std::vector<std::vector<double>> &heuristic, double alpha,
      double beta);
  static void UpdatePheromones(std::vector<std::vector<double>> &pheromones,
                               const std::vector<std::vector<int>> &ant_routes,
                               const std::vector<double> &route_lengths,
                               double rho, double Q);
};