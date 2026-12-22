/**
 * @file tests/dijkstra_test.cpp
 *
 * Тесты для алгоритма graph::Dijkstra.
 */

#include <httplib.h>
#include <random>
#include <string>
#include <vector>
#include <nlohmann/json.hpp>
#include <dijkstra.hpp>
#include <weighted_graph.hpp>
#include <weighted_oriented_graph.hpp>
#include "test_core.hpp"

static void UndirectedGraphTest();
static void DirectedGraphTest();
static void ServerTest(httplib::Client* cli);
static void RandomTest(httplib::Client* cli);
static void RandomTestHelper(httplib::Client* cli,
    const std::string& graphType);

void TestDijkstra(httplib::Client* cli) {
    TestSuite suite("TestDijkstra");

    RUN_TEST(suite, UndirectedGraphTest);
    RUN_TEST(suite, DirectedGraphTest);

    RUN_TEST_REMOTE(suite, cli, ServerTest);
    RUN_TEST_REMOTE(suite, cli, RandomTest);
}

/**
 * @brief Статический тест для неориентированного графа.
 */
static void UndirectedGraphTest() {
    graph::WeightedGraph<int> g;

    g.AddVertex(10);
    g.AddVertex(20);
    g.AddVertex(30);
    g.AddVertex(40);

    g.AddEdge(10, 20, 5);
    g.AddEdge(20, 30, 7);
    g.AddEdge(10, 30, 20);

    auto result = graph::Dijkstra(g, 10);

    REQUIRE(result.distances.at(10) == 0);
    REQUIRE(result.distances.at(20) == 5);
    REQUIRE(result.distances.at(30) == 12);
    REQUIRE(result.previous.at(30) == 20);
    REQUIRE(!result.distances.count(40));
}

/**
 * @brief Статический тест для ориентированного графа.
 */
static void DirectedGraphTest() {
    graph::WeightedOrientedGraph<int> g;

    g.AddVertex(10);
    g.AddVertex(20);
    g.AddEdge(10, 20, 5);

    auto result = graph::Dijkstra(g, 20);

    REQUIRE(result.distances.at(20) == 0);
    REQUIRE(!result.distances.count(10));
}

/**
 * @brief Статический тест серверной части алгоритма.
 * @param cli Указатель на HTTP клиент.
 */
static void ServerTest(httplib::Client* cli) {
    nlohmann::json input = R"(
{
  "graph_type": "WeightedOrientedGraph",
  "weight_type": "double",
  "source": 10,
  "vertices": [10, 20, 30, 40],
  "edges": [
    {"from": 10, "to": 20, "weight": 0.5},
    {"from": 20, "to": 30, "weight": 2.25},
    {"from": 10, "to": 30, "weight": 8.0},
    {"from": 40, "to": 10, "weight": 1.0}
  ]
}
)"_json;

    auto res = cli->Post("/Dijkstra", input.dump(),
        "application/json");

    if (!res)
        REQUIRE(false);

    REQUIRE(res->status == 200);

    nlohmann::json output = nlohmann::json::parse(res->body);

    REQUIRE(output.at("result").at("10").at("distance") == 0);
    REQUIRE(output.at("result").at("20").at("distance") == 0.5);
    REQUIRE(output.at("result").at("30").at("distance") == 2.75);
    REQUIRE(output.at("result").at("30").at("previous") == 20);
    REQUIRE(output.at("result").at("40").at("distance").is_null());
}

/**
 * @brief Случайные тесты для двух типов графов.
 * @param cli Указатель на HTTP клиент.
 */
static void RandomTest(httplib::Client* cli) {
    RandomTestHelper(cli, "WeightedGraph");
    RandomTestHelper(cli, "WeightedOrientedGraph");
}

/**
 * @brief Сравнение с алгоритмом Беллмана — Форда на случайных графах (ну а как еще проверять то).
 * @param cli Указатель на HTTP клиент.
 * @param graphType Тип графа.
 */
static void RandomTestHelper(httplib::Client* cli,
    const std::string& graphType) {
    const int numTries = 100;
    const int inf = 1000000000;

    std::mt19937 gen(12345);
    std::uniform_int_distribution<int> verticesSize(2, 15);
    std::uniform_int_distribution<int> edgeWeight(0, 20);
    std::uniform_int_distribution<int> edgeChance(0, 3);

    bool directed = graphType == "WeightedOrientedGraph";

    for (int it = 0; it < numTries; it++) {
        int n = verticesSize(gen);

        std::vector<std::size_t> vertices;

        for (int i = 0; i < n; i++)
            vertices.push_back(100 + 2 * i);

        std::vector<std::vector<int>> weights(n, std::vector<int>(n, -1));

        nlohmann::json input;

        input["graph_type"] = graphType;
        input["weight_type"] = "int";
        input["source"] = vertices[0];
        input["vertices"] = vertices;
        input["edges"] = nlohmann::json::array();

        // Генерация случайных рёбер.
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (i == j || (!directed && j <= i))
                    continue;

                if (edgeChance(gen) != 0)
                    continue;

                int w = edgeWeight(gen);
                weights[i][j] = w;

                if (!directed)
                    weights[j][i] = w;

                input["edges"].push_back({
                    { "from", vertices[i] },
                    { "to", vertices[j] },
                    { "weight", w }
                    });
            }
        }

        // Алгоритм Беллмана — Форда.
        std::vector<int> expected(n, inf);
        expected[0] = 0;

        for (int k = 0; k < n - 1; k++) {
            for (int i = 0; i < n; i++) {
                for (int j = 0; j < n; j++) {
                    if (weights[i][j] < 0 || expected[i] == inf)
                        continue;

                    int candidate = expected[i] + weights[i][j];
                    if (candidate < expected[j])
                        expected[j] = candidate;
                }
            }
        }

        // Запрашиваем результат Дейкстры у сервера.
        auto res = cli->Post("/Dijkstra", input.dump(),
            "application/json");

        if (!res)
            REQUIRE(false);

        REQUIRE(res->status == 200);

        nlohmann::json output = nlohmann::json::parse(res->body);
        const auto& result = output.at("result");

        // Сравниваем результаты.
        for (int i = 0; i < n; i++) {
            auto id = std::to_string(vertices[i]);
            const auto& distance = result.at(id).at("distance");

            if (expected[i] == inf)
                REQUIRE(distance.is_null());
            else
                REQUIRE(distance == expected[i]);
        }
    }
}