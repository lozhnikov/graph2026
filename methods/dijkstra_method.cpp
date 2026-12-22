/**
 * @file methods/dijkstra_method.cpp
 *
 * Серверная часть алгоритма Дейкстры.
 */

#include <string>
#include <stdexcept>
#include <nlohmann/json.hpp>
#include <weighted_graph.hpp>
#include <weighted_oriented_graph.hpp>
#include <dijkstra.hpp>
#include "methods.hpp"

namespace graph {

    template<typename GraphType>
    int DijkstraMethodHelper(const nlohmann::json& input,
        nlohmann::json* output);

    /**
     * @brief Метод поиска кратчайших путей.
     * @param input Входные данные в формате JSON.
     * @param output Выходные данные в формате JSON.
     * @return 0 в случае успеха, отрицательное число в случае ошибки.
     */
    int DijkstraMethod(const nlohmann::json& input,
        nlohmann::json* output) {
        try {
            std::string graphType = input.at("graph_type");
            std::string weightType = input.at("weight_type");

            if (graphType == "WeightedGraph") {
                if (weightType == "int")
                    return DijkstraMethodHelper<WeightedGraph<int>>(input, output);
                if (weightType == "double")
                    return DijkstraMethodHelper<WeightedGraph<double>>(input, output);
            }
            else if (graphType == "WeightedOrientedGraph") {
                if (weightType == "int")
                    return DijkstraMethodHelper<WeightedOrientedGraph<int>>(
                        input, output);
                if (weightType == "double")
                    return DijkstraMethodHelper<WeightedOrientedGraph<double>>(
                        input, output);
            }

            throw std::invalid_argument("Unsupported graph or weight type");
        }
        catch (const std::exception& e) {
            (*output)["error"] = e.what();
            return -1;
        }
    }

    /**
     * @brief Вспомогательная функция для запуска алгоритма по данным JSON.
     */
    template<typename GraphType>
    int DijkstraMethodHelper(const nlohmann::json& input,
        nlohmann::json* output) {
        GraphType graph;
        using Weight = typename GraphType::WeightType;

        for (const auto& vertex : input.at("vertices")) {
            graph.AddVertex(vertex.get<std::size_t>());
        }

        for (const auto& edge : input.at("edges")) {
            auto from = edge.at("from").get<std::size_t>();
            auto to = edge.at("to").get<std::size_t>();
            auto weight = edge.at("weight").get<Weight>();

            if (!graph.HasVertex(from) || !graph.HasVertex(to))
                throw std::invalid_argument("Unknown vertex");

            graph.AddEdge(from, to, weight);
        }

        auto source = input.at("source").get<std::size_t>();
        auto result = Dijkstra(graph, source);

        (*output)["result"] = nlohmann::json::object();

        for (std::size_t v : graph.Vertices()) {
            auto& item = (*output)["result"][std::to_string(v)];

            item["distance"] = nullptr;
            item["previous"] = nullptr;

            if (result.distances.count(v))
                item["distance"] = result.distances.at(v);

            if (result.previous.count(v))
                item["previous"] = result.previous.at(v);
        }

        return 0;
    }

}  // namespace graph