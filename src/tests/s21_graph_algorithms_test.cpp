#include "../s21_graph_algorithms/s21_graph_algorithms.h"

#include <gtest/gtest.h>

TEST(graph, graphAlgorithmsClassDepthWithIcorrectData) {
  Graph graph("./materials/graphMatrix_1.txt");
  GraphAlgorithms algrm;
  EXPECT_ANY_THROW(algrm.DepthFirstSearch(graph, 1000));
}

TEST(graph, graphAlgorithmsClassDepthWithCorrectData) {
  Graph graph("./materials/graphMatrix_1.txt");
  GraphAlgorithms algrm;
  EXPECT_NO_THROW(algrm.DepthFirstSearch(graph, 2));
}

TEST(graph, graphAlgorithmsClassBreadthWithIcorrectData) {
  Graph graph("./materials/graphMatrix_1.txt");
  GraphAlgorithms algrm;
  EXPECT_ANY_THROW(algrm.BreadthFirstSearch(graph, 1000));
}

TEST(graph, graphAlgorithmsClassBreadthWithCorrectData) {
  Graph graph("./materials/graphMatrix_1.txt");
  GraphAlgorithms algrm;
  EXPECT_NO_THROW(algrm.BreadthFirstSearch(graph, 2));
}

TEST(graph, graphAlgorithmsClassDeicstraWithIncorrectStart) {
  Graph graph("./materials/graphMatrix_1.txt");
  GraphAlgorithms algrm;
  EXPECT_ANY_THROW(algrm.GetShortestPathBetweenVertices(graph, 1234, 6));
}

TEST(graph, graphAlgorithmsClassDeicstraWithCorrect) {
  Graph graph("./materials/graphMatrix_1.txt");
  GraphAlgorithms algrm;
  EXPECT_NO_THROW(algrm.GetShortestPathBetweenVertices(graph, 1, 6));
}

TEST(graph, graphAlgorithmsClassFroidWithCorrect) {
  Graph graph("./materials/graphMatrix_1.txt");
  GraphAlgorithms algrm;
  EXPECT_NO_THROW(algrm.GetShortestPathsBetweenAllVertices(graph));
}

TEST(graph, graphAlgorithmsClassSpanningWithCorrect) {
  Graph graph("./materials/graphMatrix_1.txt");
  GraphAlgorithms algrm;
  EXPECT_NO_THROW(algrm.GetLeastSpanningTree(graph));
}

TEST(graph, graphAlgorithmsClassSpanningWithTravelingCorrect) {
  Graph graph("./materials/graphMatrix_1.txt");
  GraphAlgorithms algrm;
  EXPECT_NO_THROW(algrm.SolveTravelingSalesmanProblem(graph));
}