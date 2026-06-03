/**
 * @file tests/test.hpp
 * @author Mikhail Lozhnikov
 *
 * Заголовочный файл для объявлений основных тестовых функций.
 */

#ifndef TESTS_TEST_HPP_
#define TESTS_TEST_HPP_

#include <httplib.h>

void TestGraph();
void TestOrientedGraph();
void TestWeightedGraph();
void TestWeightedOrientedGraph();
void TestDijkstra(httplib::Client* cli);

#endif  // TESTS_TEST_HPP_
