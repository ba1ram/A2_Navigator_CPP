#pragma once
#include <string>
#include <vector>

class Graph {
 public:
  Graph() = default;
  Graph(std::string filename) { LoadGraphFromFile(filename); }
  void LoadGraphFromFile(std::string filename);
  void ExportGraphToDot(std::string filename);

  int GetSize() const;
  int GetWeight(int i, int j) const;

 private:
  bool isSymmetricMatrix();

 private:
  int _size;
  std::vector<std::vector<int>> _adjacMatrix;
};