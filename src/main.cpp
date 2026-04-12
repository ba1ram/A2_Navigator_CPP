#include <iomanip>
#include <iostream>
#include <limits>

#include "s21_graph/s21_graph.h"
#include "s21_graph_algorithms/s21_graph_algorithms.h"

void PrintMenu() {
  std::cout << "\n========== МЕНЮ ГРАФОВ ==========\n";
  std::cout << "1. Загрузить граф из файла\n";
  std::cout << "2. Обход в ширину (BFS)\n";
  std::cout << "3. Обход в глубину (DFS)\n";
  std::cout << "4. Поиск кратчайшего пути между двумя вершинами (Дейкстра)\n";
  std::cout << "5. Поиск кратчайших путей между всеми парами вершин "
               "(Флойд-Уоршелл)\n";
  std::cout << "6. Поиск минимального остовного дерева (Прим)\n";
  std::cout << "7. Решение задачи коммивояжера (Муравьиный алгоритм)\n";
  std::cout << "0. Выход\n";
  std::cout << "Выберите действие: ";
}

void PrintMatrix(const std::vector<std::vector<int>> &matrix) {
  int size = matrix.size();
  std::cout << "    ";
  for (int j = 0; j < size; j++) {
    std::cout << std::setw(4) << j + 1;
  }
  std::cout << "\n    " << std::string(size * 4, '-') << "\n";

  for (int i = 0; i < size; i++) {
    std::cout << std::setw(2) << i + 1 << " |";
    for (int j = 0; j < size; j++) {
      if (matrix[i][j] == INT32_MAX) {
        std::cout << std::setw(4) << "INF";
      } else {
        std::cout << std::setw(4) << matrix[i][j];
      }
    }
    std::cout << "\n";
  }
}

void PrintRoute(const std::vector<int> &route, double distance) {
  std::cout << "Маршрут: ";
  for (size_t i = 0; i < route.size(); i++) {
    std::cout << route[i];
    if (i < route.size() - 1) std::cout << " -> ";
  }
  std::cout << "\nДлина маршрута: " << std::fixed << std::setprecision(2)
            << distance << "\n";
}

int GetVertexNumber(int max_size, const std::string &prompt) {
  int vertex;
  while (true) {
    std::cout << prompt;
    std::cin >> vertex;

    if (std::cin.fail() || vertex < 1 || vertex > max_size) {
      std::cin.clear();
      std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
      std::cout << "Ошибка! Введите число от 1 до " << max_size << ": ";
    } else {
      break;
    }
  }
  return vertex;
}

int main() {
  Graph graph;
  bool graph_loaded = false;
  int choice;

  std::cout << "Программа для работы с графами\n";

  do {
    PrintMenu();
    std::cin >> choice;

    if (std::cin.fail()) {
      std::cin.clear();
      std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
      std::cout << "Ошибка ввода! Попробуйте снова.\n";
      continue;
    }

    try {
      switch (choice) {
        case 1: {
          std::string filename;
          std::cout << "Введите имя файла: ";
          std::cin >> filename;

          graph.LoadGraphFromFile(filename);
          graph_loaded = true;
          std::cout << "Граф успешно загружен! Размер: " << graph.GetSize()
                    << "x" << graph.GetSize() << "\n";
          break;
        }

        case 2: {
          if (!graph_loaded)
            throw std::runtime_error("Сначала загрузите граф!");

          int start =
              GetVertexNumber(graph.GetSize(), "Введите начальную вершину: ");

          std::vector<int> result =
              GraphAlgorithms::BreadthFirstSearch(graph, start - 1);

          std::cout << "Результат BFS: ";
          for (int v : result) std::cout << v << " ";
          std::cout << "\n";
          break;
        }

        case 3: {
          if (!graph_loaded)
            throw std::runtime_error("Сначала загрузите граф!");

          int start =
              GetVertexNumber(graph.GetSize(), "Введите начальную вершину: ");

          std::vector<int> result =
              GraphAlgorithms::DepthFirstSearch(graph, start - 1);

          std::cout << "Результат DFS: ";
          for (int v : result) std::cout << v << " ";
          std::cout << "\n";
          break;
        }

        case 4: {
          if (!graph_loaded)
            throw std::runtime_error("Сначала загрузите граф!");

          int v1 = GetVertexNumber(graph.GetSize(), "Введите первую вершину: ");
          int v2 = GetVertexNumber(graph.GetSize(), "Введите вторую вершину: ");

          int distance =
              GraphAlgorithms::GetShortestPathBetweenVertices(graph, v1, v2);

          std::cout << "Кратчайшее расстояние между " << v1 << " и " << v2
                    << ": " << distance << "\n";
          break;
        }

        case 5: {
          if (!graph_loaded)
            throw std::runtime_error("Сначала загрузите граф!");

          auto result =
              GraphAlgorithms::GetShortestPathsBetweenAllVertices(graph);

          std::cout << "Матрица кратчайших путей:\n";
          PrintMatrix(result);
          break;
        }

        case 6: {
          if (!graph_loaded)
            throw std::runtime_error("Сначала загрузите граф!");

          auto result = GraphAlgorithms::GetLeastSpanningTree(graph);

          std::cout << "Матрица смежности минимального остовного дерева:\n";
          PrintMatrix(result);
          break;
        }

        case 7: {
          if (!graph_loaded)
            throw std::runtime_error("Сначала загрузите граф!");

          TsmResult result =
              GraphAlgorithms::SolveTravelingSalesmanProblem(graph);

          std::cout << "Решение задачи коммивояжера:\n";
          PrintRoute(result.vertices, result.distance);
          break;
        }

        case 0:
          std::cout << "Выход из программы.\n";
          break;

        default:
          std::cout << "Неверный выбор! Попробуйте снова.\n";
      }
    } catch (const std::exception &e) {
      std::cout << "Ошибка: " << e.what() << "\n";
    }

  } while (choice != 0);

  return 0;
}