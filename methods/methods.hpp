/**
 * @file methods/main.cpp
 * @author Mikhail Lozhnikov
 *
 * Серверная часть приложения.
 */

#include <httplib.h>
#include <nlohmann/json.hpp>
#include "methods.hpp"

int main(int argc, char* argv[]) {
  httplib::Server svr;

  svr.Post("/BreadthFirstTraversal", [&](const httplib::Request& req,
      httplib::Response& res) {
    nlohmann::json input = nlohmann::json::parse(req.body);
    nlohmann::json output;

    if (graph::BreadthFirstTraversalMethod(input, &output) < 0)
      res.status = 400;

    res.set_content(output.dump(), "application/json");
  });

  svr.Post("/Dijkstra", [&](const httplib::Request& req, httplib::Response& res) {
    nlohmann::json input = nlohmann::json::parse(req.body);
    nlohmann::json output;

    if (graph::DijkstraMethod(input, &output) < 0)
      res.status = 400;

    res.set_content(output.dump(), "application/json");
  });

  svr.listen("localhost", 8080);

  return 0;
}
