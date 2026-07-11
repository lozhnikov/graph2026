#include "test.hpp"
#include "levit.hpp"
#include <cassert>
#include <iostream>

void TestLevit() {
    std::cout << "Testing Levit algorithm..." << std::endl;
    
    // Тест 1: Простой граф
    {
        graph::Graph g(3);
        g[0] = {{1, 1}, {2, 4}};
        g[1] = {{2, 2}};
        
        auto result = graph::Levit(g, 0);
        assert(result.distances[0] == 0);
        assert(result.distances[1] == 1);
        assert(result.distances[2] == 3);
        std::cout << "  Test 1 passed" << std::endl;
    }
    
    // Тест 2: Граф с отрицательными ребрами
    {
        graph::Graph g(3);
        g[0] = {{1, 1}, {2, 4}};
        g[1] = {{2, -2}};
        
        auto result = graph::Levit(g, 0);
        assert(result.distances[0] == 0);
        assert(result.distances[1] == 1);
        assert(result.distances[2] == -1);
        std::cout << "  Test 2 passed" << std::endl;
    }
    
    std::cout << "All tests passed!" << std::endl;
}