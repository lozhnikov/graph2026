cmake_minimum_required(VERSION 3.10)

project(graph)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(GRAPH_INCLUDE_DIRS ${CMAKE_SOURCE_DIR}/include)
set(GRAPH_LIBS)

include_directories(${GRAPH_INCLUDE_DIRS})

add_executable(
  graph_server
  include/breadth_first_traversal.hpp
  include/dijkstra.hpp
  include/graph.hpp
  include/iterators.hpp
  include/oriented_graph.hpp
  include/weighted_graph.hpp
  include/weighted_oriented_graph.hpp
  methods/breadth_first_traversal_method.cpp
  methods/dijkstra_method.cpp
  methods/main.cpp
  methods/methods.hpp
)

target_link_libraries(graph_server ${GRAPH_LIBS})

add_executable(
  graph_test
  include/breadth_first_traversal.hpp
  include/dijkstra.hpp
  include/graph.hpp
  include/iterators.hpp
  include/oriented_graph.hpp
  include/weighted_graph.hpp
  include/weighted_oriented_graph.hpp
  tests/breadth_first_traversal_test.cpp
  tests/dijkstra_test.cpp
  tests/graph_test.cpp
  tests/io.hpp
  tests/main.cpp
)

target_link_libraries(graph_test ${GRAPH_LIBS})

