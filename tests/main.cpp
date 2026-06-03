/**
 * @file tests/main.cpp
 * @author Mikhail Lozhnikov
 *
 * Файл с функцией main() для клиентской части программы (набора тестов).
 */

#include <httplib.h>
#include <string>
#include <cstdio>
#include "test.hpp"
#include "test_core.hpp"

int main(int argc, char* argv[]) {
  int port = 8080;
  std::string host = "127.0.0.1";

  TestGraph();
  TestOrientedGraph();
  TestWeightedGraph();
  TestWeightedOrientedGraph();

  if (argc >= 2) {
    host = std::string(argv[1]);
  }

  if (argc >= 3) {
    if (std::sscanf(argv[2], "%d", &port) != 1)
      return -1;
  }

  std::string url = host + ":" + std::to_string(port);
  httplib::Client cli(url.c_str());

  TestDijkstra(&cli);

  httplib::Result res = cli.Get("/stop");

  if (res->status != 200)
    return -1;

  return TestSuite::Status();
}
