#ifndef PITZ_GRAPH_HPP
#define PITZ_GRAPH_HPP

#include <vector>
#include <unordered_map>
#include <cstdint>

// krawędź skierowana
struct Edge {
    int64_t target_id;
    double weight; // Dystans w metrach
};

// skrzyżowanie z wspołrzędnymi
struct GraphNode {
    double lat;
    double lon;
    std::vector<Edge> edges;
};

struct Node {
    double lat;
    double lon;
};

using Graph = std::unordered_map<int64_t, GraphNode>;

#endif //PITZ_GRAPH_HPP
