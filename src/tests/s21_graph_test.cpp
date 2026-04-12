#include "../s21_graph/s21_graph.h"

#include <gtest/gtest.h>

TEST(graph, graphClassInitWithIncorrectPath) {
  EXPECT_ANY_THROW(Graph graph("./materials/Biba.txt"));
}

TEST(graph, graphClassInitWithEmptyFile) {
  EXPECT_ANY_THROW(Graph graph("./materials/emptyFile.txt"));
}

TEST(graph, graphClassInitWithIncorrectMatrixSize) {
  EXPECT_ANY_THROW(Graph graph("./materials/graphMatrix_incorrectSize.txt"));
}

TEST(graph, graphClassInitWithSymbolInData) {
  EXPECT_ANY_THROW(Graph graph("./materials/graphMatrix_symbolInData.txt"));
}

TEST(graph, graphClassInitWithExtraData) {
  EXPECT_ANY_THROW(Graph graph("./materials/graphMatrix_extraData.txt"));
}

TEST(graph, graphClassInitCorrect) {
  EXPECT_NO_THROW(Graph graph("./materials/graphMatrix_1.txt"));
}

TEST(graph, graphClassExportWithIncorrectPath) {
  Graph graph("./materials/graphMatrix_1.txt");
  EXPECT_ANY_THROW(graph.ExportGraphToDot("../Timofei/sosamba.txt"));
}

TEST(graph, graphClassExportWithCorrectlyFile) {
  Graph graph("./materials/graphMatrix_1.txt");
  EXPECT_NO_THROW(graph.ExportGraphToDot("./temporary.txt"));
}
