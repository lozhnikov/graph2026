#include "methods.hpp"
#include "levit.hpp"
#include <nlohmann/json.hpp>

namespace graph {

int LevitMethod(const nlohmann::json& input, nlohmann::json* output) {
  try {
    int n = input["n"];
    int start = input["start"];

    Graph g(n);

    if (input.contains("edges")) {
      for (const auto& edge : input["edges"]) {
        int from = edge["from"];
        int to = edge["to"];
        int weight = edge["weight"];
        g[from].push_back({to, weight});
      }
    }

    auto result = Levit(g, start);

    (*output)["distances"] = result.distances;
    (*output)["parents"] = result.parents;
    (*output)["hasNegativeCycle"] = result.hasNegativeCycle;

    return 0;

  } catch (const std::exception& e) {
    (*output)["error"] = e.what();
    return 1;
  }
}

}  // namespace graph