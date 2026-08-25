#include "s21_graph.h"

#include <cstring>
#include <fstream>
#include <iostream>

void Graph::LoadGraphFromFile(std::string filename) {
  std::ifstream file;
  file.open(filename);
  if (!file.is_open()) {
    throw std::runtime_error("Failed to open file: " + filename + " - " +
                             strerror(errno));
  }

  file >> _size;
  if (file.fail()) {
    throw std::runtime_error("Failed to read matrix size");
  }
  if (_size <= 0) {
    throw std::runtime_error("Matrix size must be positive");
  }

  _adjacMatrix.resize(_size);
  for (int i = 0; i < _size; i++) {
    _adjacMatrix[i].resize(_size);
  }

  for (int i = 0; i < _size; i++) {
    for (int j = 0; j < _size; j++) {
      if (!(file >> _adjacMatrix[i][j])) {
        throw std::runtime_error("Failed to read matrix element at [" +
                                 std::to_string(i) + "][" + std::to_string(j) +
                                 "]");
      }
    }
  }

  char extra;
  if (file >> extra) {
    throw std::runtime_error("Extra data found after matrix");
  }
}

bool Graph::isSymmetricMatrix() {
  if (_adjacMatrix.empty()) {
    throw std::invalid_argument("Matrix is empty");
  }

  size_t n = _adjacMatrix.size();

  for (const auto& row : _adjacMatrix) {
    if (row.size() != n) throw std::invalid_argument("Matrix is not square");
  }

  for (size_t i = 0; i < n; ++i) {
    for (size_t j = i + 1; j < n; ++j) {
      if (_adjacMatrix[i][j] != _adjacMatrix[j][i]) return false;
    }
  }

  return true;
}

void Graph::ExportGraphToDot(std::string filename) {
  std::ofstream file(filename);
  if (!file.is_open()) {
    throw std::runtime_error("Failed to open file: " + filename + " - " +
                             strerror(errno));
  }

  bool is_undirected = isSymmetricMatrix();
  file << (is_undirected ? "graph graphname {\n" : "digraph graphname {\n");

  std::string edge_op = is_undirected ? " -- " : " -> ";

  for (size_t i = 0; i < _adjacMatrix.size(); i++) {
    size_t j_start = is_undirected ? i : 0;
    for (size_t j = j_start; j < _adjacMatrix[i].size(); j++) {
      if (_adjacMatrix[i][j] == 0) continue;

      if (is_undirected && j < i) continue;

      file << "\t" << i + 1 << edge_op << j + 1
           << " [label=" << _adjacMatrix[i][j] << "];\n";
    }
  }

  file << "}\n";
}

int Graph::GetSize() const { return _size; }
int Graph::GetWeight(int i, int j) const { return _adjacMatrix[i][j]; }
