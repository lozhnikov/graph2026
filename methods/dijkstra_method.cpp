/**
 * @file dijkstra_method.cpp
 * @author Glotov Mikhail
 *
 * @brief Серверная часть алгоритма Дейкстры.
 */

#include <string>
#include <vector>
#include <nlohmann/json.hpp>
#include <weighted_graph.hpp>
#include <weighted_oriented_graph.hpp>
#include <dijkstra.hpp>

using graph::WeightedGraph;
using graph::WeightedOrientedGraph;
using graph::INF;

namespace graph {

template<typename GraphType>
int DijkstraMethodHelper(const nlohmann::json& input,
                         nlohmann::json* output);

/**
 * @brief Метод Дейкстры.
 *
 * @param input Входные данные в формате JSON
 * @param output Выходные данные в формате JSON
 * @return 0 при успехе, -1 при ошибке
 */
int DijkstraMethod(const nlohmann::json& input,
                   nlohmann::json* output) {
  std::string graphType = input.at("graph_type");
  if (graphType == "WeightedGraph") {
    return DijkstraMethodHelper<WeightedGraph<int> >(input, output);
  } else if (graphType == "WeightedOrientedGraph") {
    return DijkstraMethodHelper<WeightedOrientedGraph<int> >(input,
                                                             output);
  }
  return -1;
}

template<typename GraphType>
int DijkstraMethodHelper(const nlohmann::json& input,
                         nlohmann::json* output) {
  GraphType graph;
  for (const auto& vertex : input.at("vertices")) {
    graph.AddVertex(vertex);
  }
  for (const auto& edge : input.at("edges")) {
    graph.AddEdge(edge.at("from"), edge.at("to"), edge.at("weight"));
  }
  size_t start = input.at("start");

  std::vector<int> distances, parents;
  Dijkstra(graph, start, distances, parents);

  nlohmann::json result = nlohmann::json::array();
  for (size_t i = 0; i < distances.size(); ++i) {
    nlohmann::json item;
    item["vertex"] = i;
    if (distances[i] == INF) {
      item["distance"] = -1;
      item["path"] = nlohmann::json::array();
    } else {
      item["distance"] = distances[i];
      item["path"] = RestorePath(parents, start, i);
    }
    result.push_back(item);
  }
  (*output)["result"] = result;
  return 0;
}

}  // namespace graph
