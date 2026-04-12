#include "s21_graph_algorithms.h"

#include <algorithm>
#include <cmath>
#include <queue>
#include <random>
#include <stdexcept>

#include "../helpers/s21_queue.h"
#include "../helpers/s21_stack.h"

std::vector<int> GraphAlgorithms::DepthFirstSearch(Graph &graph,
                                                   int start_vertex) {
  if (start_vertex < 0 || start_vertex >= graph.GetSize()) {
    throw std::out_of_range("Invalid start vertex");
  }
  std::vector<int> result = {};
  s21::stack<int> stack;
  std::vector<bool> visited(graph.GetSize(), false);

  stack.push(start_vertex);
  visited[start_vertex] = true;

  while (!stack.empty()) {
    int vertex = stack.top();
    stack.pop();

    result.push_back(vertex + 1);

    for (int neighbor = 0; neighbor < graph.GetSize(); neighbor++) {
      if (graph.GetWeight(vertex, neighbor) != 0 && !visited[neighbor]) {
        visited[neighbor] = true;
        stack.push(neighbor);
      }
    }
  }

  return result;
}

std::vector<int> GraphAlgorithms::BreadthFirstSearch(Graph &graph,
                                                     int start_vertex) {
  if (start_vertex < 0 || start_vertex >= graph.GetSize()) {
    throw std::out_of_range("Invalid start vertex");
  }
  std::vector<int> result = {};
  s21::queue<int> queue = {};
  std::vector<bool> visited(graph.GetSize(), false);

  queue.push(start_vertex);
  visited[start_vertex] = true;

  while (!queue.empty()) {
    int vertex = queue.front();
    queue.pop();

    result.push_back(vertex + 1);

    for (int neighbor = 0; neighbor < graph.GetSize(); neighbor++) {
      if (graph.GetWeight(vertex, neighbor) != 0 && !visited[neighbor]) {
        visited[neighbor] = true;
        queue.push(neighbor);
      }
    }
  }
  return result;
}

int GraphAlgorithms::GetShortestPathBetweenVertices(Graph &graph, int vertex1,
                                                    int vertex2) {
  int size = graph.GetSize();

  if (vertex1 < 1 || vertex1 > size || vertex2 < 1 || vertex2 > size) {
    throw std::out_of_range("Invalid vertex");
  }
  vertex1--;
  vertex2--;

  std::vector<int> dist(size, INT32_MAX);
  dist[vertex1] = 0;

  std::vector<int> visited(size, false);

  std::priority_queue<std::pair<int, int>, std::vector<std::pair<int, int>>,
                      std::greater<std::pair<int, int>>>
      pq;

  pq.push({0, vertex1});

  while (!pq.empty()) {
    int current_dist = pq.top().first;
    int current = pq.top().second;
    pq.pop();

    if (visited[current]) continue;

    visited[current] = true;

    if (current == vertex2) {
      return current_dist;
    }

    for (int neighbor = 0; neighbor < size; neighbor++) {
      int weight = graph.GetWeight(current, neighbor);

      if (weight != 0 && !visited[neighbor]) {
        int new_dist = current_dist + weight;

        if (new_dist < dist[neighbor]) {
          dist[neighbor] = new_dist;
          pq.push({new_dist, neighbor});
        }
      }
    }
  }

  throw std::runtime_error("No path exists");
}

std::vector<std::vector<int>>
GraphAlgorithms::GetShortestPathsBetweenAllVertices(Graph &graph) {
  int size = graph.GetSize();

  const int INF = INT32_MAX / 2;
  std::vector<std::vector<int>> dist(size, std::vector<int>(size, INF));

  for (int i = 0; i < size; i++) {
    dist[i][i] = 0;
    for (int j = 0; j < size; j++) {
      int weight = graph.GetWeight(i, j);
      if (weight != 0) {
        dist[i][j] = weight;
      }
    }
  }

  for (int k = 0; k < size; k++) {
    for (int i = 0; i < size; i++) {
      for (int j = 0; j < size; j++) {
        if (dist[i][k] < INF && dist[k][j] < INF) {
          dist[i][j] = std::min(dist[i][j], dist[i][k] + dist[k][j]);
        }
      }
    }
  }

  return dist;
}

std::vector<std::vector<int>> GraphAlgorithms::GetLeastSpanningTree(
    Graph &graph) {
  int size = graph.GetSize();
  std::vector<std::vector<int>> mst(size, std::vector<int>(size, 0));
  std::vector<bool> in_mst(size, false);
  std::vector<int> parent(size, -1);

  std::priority_queue<std::pair<int, int>> pq;

  pq.push({0, 0});

  while (!pq.empty()) {
    int u = pq.top().second;
    int weight = -pq.top().first;
    pq.pop();

    if (in_mst[u]) continue;

    in_mst[u] = true;

    if (parent[u] != -1) {
      mst[u][parent[u]] = weight;
      mst[parent[u]][u] = weight;
    }

    for (int v = 0; v < size; v++) {
      int w = graph.GetWeight(u, v);

      if (w != 0 && !in_mst[v]) {
        parent[v] = u;
        pq.push({-w, v});
      }
    }
  }

  for (bool v : in_mst) {
    if (!v) {
      throw std::runtime_error("Graph is not connected");
    }
  }

  return mst;
}

TsmResult GraphAlgorithms::SolveTravelingSalesmanProblem(Graph &graph) {
  int size = graph.GetSize();

  if (size < 2) {
    throw std::runtime_error("Graph must have at least 2 vertices");
  }

  const int num_ants =
      size;  // количество муравьев (обычно равно числу городов)
  const int max_iterations = 100;  // максимальное количество итераций
  const double alpha = 1.0;  // влияние феромонов
  const double beta = 2.0;  // влияние эвристики (расстояния)
  const double rho = 0.5;  // коэффициент испарения
  const double Q = 100.0;  // константа для обновления феромонов
  const double initial_pheromone = 1.0;  // начальный уровень феромонов

  std::vector<std::vector<double>> pheromones(
      size, std::vector<double>(size, initial_pheromone));

  std::vector<std::vector<double>> heuristic(size,
                                             std::vector<double>(size, 0.0));
  for (int i = 0; i < size; i++) {
    for (int j = 0; j < size; j++) {
      if (i != j) {
        int weight = graph.GetWeight(i, j);
        if (weight == 0) {
          heuristic[i][j] = 1e-10;
        } else {
          heuristic[i][j] = 1.0 / weight;
        }
      }
    }
  }

  std::vector<int> best_route;
  double best_distance = std::numeric_limits<double>::max();

  std::random_device rd;
  std::mt19937 gen(rd());

  for (int iteration = 0; iteration < max_iterations; iteration++) {
    std::vector<std::vector<int>> ant_routes(num_ants);
    std::vector<double> route_lengths(num_ants, 0.0);

    for (int ant = 0; ant < num_ants; ant++) {
      std::uniform_int_distribution<> dist(0, size - 1);
      int start_city = dist(gen);

      std::vector<int> route = ConstructAntRoute(graph, start_city, pheromones,
                                                 heuristic, alpha, beta);

      if (static_cast<int>(route.size()) == size + 1) {
        ant_routes[ant] = route;
        route_lengths[ant] = CalculateRouteLength(graph, route);

        if (route_lengths[ant] < best_distance) {
          best_distance = route_lengths[ant];
          best_route = route;
        }
      }
    }

    UpdatePheromones(pheromones, ant_routes, route_lengths, rho, Q);
  }

  if (best_route.empty()) {
    throw std::runtime_error(
        "No valid route found. Graph may not be complete.");
  }

  for (int &city : best_route) {
    city += 1;
  }

  return {best_route, best_distance};
}

double GraphAlgorithms::CalculateRouteLength(const Graph &graph,
                                             const std::vector<int> &route) {
  double length = 0.0;
  for (size_t i = 0; i < route.size() - 1; i++) {
    length += graph.GetWeight(route[i], route[i + 1]);
  }
  return length;
}

int GraphAlgorithms::SelectNextCity(
    int current_city, const std::vector<bool> &visited,
    const std::vector<std::vector<double>> &pheromones,
    const std::vector<std::vector<double>> &heuristic, double alpha,
    double beta) {
  int size = visited.size();
  std::vector<double> probabilities(size, 0.0);
  double sum = 0.0;

  for (int next = 0; next < size; next++) {
    if (!visited[next]) {
      probabilities[next] = std::pow(pheromones[current_city][next], alpha) *
                            std::pow(heuristic[current_city][next], beta);
      sum += probabilities[next];
    }
  }

  if (sum == 0) {
    return -1;
  }

  for (int i = 0; i < size; i++) {
    probabilities[i] /= sum;
  }

  std::random_device rd;
  std::mt19937 gen(rd());
  std::uniform_real_distribution<> dis(0.0, 1.0);
  double r = dis(gen);

  double cumulative = 0.0;
  for (int next = 0; next < size; next++) {
    if (!visited[next]) {
      cumulative += probabilities[next];
      if (r <= cumulative) {
        return next;
      }
    }
  }

  return -1;
}

std::vector<int> GraphAlgorithms::ConstructAntRoute(
    const Graph &graph, int start_city,
    const std::vector<std::vector<double>> &pheromones,
    const std::vector<std::vector<double>> &heuristic, double alpha,
    double beta) {
  int size = graph.GetSize();
  std::vector<int> route;
  std::vector<bool> visited(size, false);

  int current_city = start_city;
  route.push_back(current_city);
  visited[current_city] = true;

  for (int step = 1; step < size; step++) {
    int next_city = SelectNextCity(current_city, visited, pheromones, heuristic,
                                   alpha, beta);

    if (next_city == -1) {
      return {};
    }

    route.push_back(next_city);
    visited[next_city] = true;
    current_city = next_city;
  }

  if (graph.GetWeight(current_city, start_city) != 0) {
    route.push_back(start_city);
    return route;
  } else {
    return {};
  }
}

void GraphAlgorithms::UpdatePheromones(
    std::vector<std::vector<double>> &pheromones,
    const std::vector<std::vector<int>> &ant_routes,
    const std::vector<double> &route_lengths, double rho, double Q) {
  int size = pheromones.size();

  // Испарение феромонов
  for (int i = 0; i < size; i++) {
    for (int j = 0; j < size; j++) {
      pheromones[i][j] *= (1.0 - rho);
      if (pheromones[i][j] < 0.0001) {
        pheromones[i][j] = 0.0001;
      }
    }
  }

  for (size_t ant = 0; ant < ant_routes.size(); ant++) {
    if (ant_routes[ant].empty()) continue;

    double delta = Q / route_lengths[ant];

    for (size_t i = 0; i < ant_routes[ant].size() - 1; i++) {
      int from = ant_routes[ant][i];
      int to = ant_routes[ant][i + 1];
      pheromones[from][to] += delta;
      pheromones[to][from] += delta;
    }
  }
}