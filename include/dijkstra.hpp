/**
 * @file include/dijkstra.hpp
 *
 * Алгоритм Дейкстры.
 */

#ifndef INCLUDE_DIJKSTRA_HPP_
#define INCLUDE_DIJKSTRA_HPP_

#include <cstddef>
#include <limits>
#include <stdexcept>
#include <type_traits>
#include <unordered_map>
#include <unordered_set>

namespace graph {

    template<typename Distance>
    struct DijkstraResult {
        std::unordered_map<std::size_t, Distance> distances;
        std::unordered_map<std::size_t, std::size_t> previous;
    };

    /**
     * @brief Алгоритм Дейкстры.
     * @param graph Взвешенный граф.
     * @param source Номер начальной вершины.
     * @return Кратчайшие расстояния и предшественники вершин.
     *
     * Веса всех рёбер должны быть неотрицательными.
     * Недостижимые вершины отсутствуют в словаре расстояний.
     */
    template<typename GraphType>
    auto Dijkstra(const GraphType& graph, std::size_t source) {
        using Weight = typename GraphType::WeightType;
        using Distance = std::common_type_t<Weight, long long>;

        if (!graph.HasVertex(source))
            throw std::invalid_argument("Unknown source vertex");

        // Проверка весов рёбер.
        for (std::size_t v : graph.Vertices()) {
            for (std::size_t u : graph.Edges(v)) {
                if (!(graph.EdgeWeight(v, u) >= 0))
                    throw std::invalid_argument("Negative or invalid edge weight");
            }
        }

        DijkstraResult<Distance> result;
        std::unordered_set<std::size_t> used;

        result.distances[source] = 0;

        while (true) {
            std::size_t v = 0;
            Distance best = 0;
            bool found = false;

            // Выбираем необработанную вершину с минимальным расстоянием.
            for (std::size_t id : graph.Vertices()) {
                if (used.count(id) || !result.distances.count(id))
                    continue;

                Distance distance = result.distances.at(id);
                if (!found || distance < best) {
                    v = id;
                    best = distance;
                    found = true;
                }
            }

            if (!found)
                break;

            used.insert(v);

            // Релаксация рёбер.
            for (std::size_t u : graph.Edges(v)) {
                if (used.count(u))
                    continue;

                Distance weight = graph.EdgeWeight(v, u);

                if (weight > std::numeric_limits<Distance>::max() - best)
                    throw std::overflow_error("Distance overflow");

                Distance candidate = best + weight;

                if (!result.distances.count(u) ||
                    candidate < result.distances.at(u)) {
                    result.distances[u] = candidate;
                    result.previous[u] = v;
                }
            }
        }

        return result;
    }

}  // namespace graph

#endif  // INCLUDE_DIJKSTRA_HPP_