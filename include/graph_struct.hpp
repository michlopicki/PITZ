#ifndef PITZ_GRAPH_HPP
#define PITZ_GRAPH_HPP

#include <vector>
#include <cstdint>

// krawędź skierowana
struct Edge {
    int32_t target_id; // wewnętrzny ID
    double weight; // Dystans w metrach
};

// skrzyżowanie z wspołrzędnymi
struct GraphNode {
    int64_t osm_id; // Oryginalne ID osm
    double lat;
    double lon;
    std::vector<Edge> edges;
};

struct Node {
    double lat;
    double lon;
};

using Graph = std::vector<GraphNode>;

#endif //PITZ_GRAPH_HPP
