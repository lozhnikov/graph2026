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

int DijkstraMethod(const nlohmann::json& input, nlohmann::json* output) {
  std::string graphType = input.at("graph_type");
  if (graphType == "WeightedGraph") {
    WeightedGraph<int> graph;
    for (auto& v : input.at("vertices")) graph.AddVertex(v);
    for (auto& e : input.at("edges")) {
      graph.AddEdge(e.at("from"), e.at("to"), e.at("weight"));
    }
    size_t start = input.at("start");
    std::vector<int> dist, parents;
    Dijkstra(graph, start, dist, parents);
    for (size_t i = 0; i < dist.size(); ++i) {
      if (dist[i] == INF) {
        (*output)["result"][i]["distance"] = -1;
      } else {
        (*output)["result"][i]["distance"] = dist[i];
        (*output)["result"][i]["path"] = RestorePath(parents, start, i);
      }
    }
    return 0;
  }
  else if (graphType == "WeightedOrientedGraph") {
    WeightedOrientedGraph<int> graph;
    for (auto& v : input.at("vertices")) graph.AddVertex(v);
    for (auto& e : input.at("edges")) {
      graph.AddEdge(e.at("from"), e.at("to"), e.at("weight"));
    }
    size_t start = input.at("start");
    std::vector<int> dist, parents;
    Dijkstra(graph, start, dist, parents);
    for (size_t i = 0; i < dist.size(); ++i) {
      if (dist[i] == INF) {
        (*output)["result"][i]["distance"] = -1;
      } else {
        (*output)["result"][i]["distance"] = dist[i];
        (*output)["result"][i]["path"] = RestorePath(parents, start, i);
      }
    }
    return 0;
  }
  return -1;
}

}  // namespace graph
