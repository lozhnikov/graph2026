/**
 * @file tests/main.cpp
 * @author Mikhail Lozhnikov
 *
 * Клиентская часть для запуска тестов.
 */

#include <iostream>
#include <httplib.h>
#include "test.hpp"
#include "test_core.hpp"

int main(int argc, char* argv[]) {
  httplib::Client cli("localhost", 8080);

  TestBreadthFirstTraversal(&cli);
  TestDijkstra(&cli);

  std::cout << "All tests passed!" << std::endl;

  return 0;
}
