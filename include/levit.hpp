#ifndef LEVIT_HPP
#define LEVIT_HPP

#include <vector>
#include <deque>
#include <utility>

namespace graph {

using Edge = std::pair<int, int>;
using Graph = std::vector<std::vector<Edge>>;

struct LevitResult {
    std::vector<int> distances;
    std::vector<int> parents;
    bool hasNegativeCycle;
};

template<typename T = Graph>
LevitResult Levit(const T& graph, int start) {
    const int INF = 1000000000;
    int n = graph.size();
    
    LevitResult result;
    result.distances.assign(n, INF);
    result.parents.assign(n, -1);
    result.hasNegativeCycle = false;
    
    std::vector<int> status(n, 0);
    std::deque<int> queue;
    
    result.distances[start] = 0;
    queue.push_back(start);
    status[start] = 1;
    
    int iterations = 0;
    const int MAX_ITERATIONS = n * n + 1;
    
    while (!queue.empty() && iterations < MAX_ITERATIONS) {
        iterations++;
        
        int v = queue.front();
        queue.pop_front();
        status[v] = 2;
        
        for (const auto& edge : graph[v]) {
            int to = edge.first;
            int weight = edge.second;
            
            if (result.distances[to] > result.distances[v] + weight) {
                result.distances[to] = result.distances[v] + weight;
                result.parents[to] = v;
                
                if (status[to] == 0) {
                    queue.push_back(to);
                    status[to] = 1;
                } else if (status[to] == 2) {
                    queue.push_front(to);
                    status[to] = 1;
                }
            }
        }
    }
    
    if (iterations >= MAX_ITERATIONS) {
        result.hasNegativeCycle = true;
    }
    
    return result;
}

} // namespace graph

#endif // LEVIT_HPP