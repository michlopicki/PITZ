#ifndef PITZ_GRAPH_HPP
#define PITZ_GRAPH_HPP

#include <vector>
#include <string>
#include <limits>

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

struct RoutingState {
    std::vector<double> dist_f;
    std::vector<double> dist_b;
    std::vector<int32_t> parent_f;
    std::vector<int32_t> parent_b;
    std::vector<bool> visited_f;
    std::vector<bool> visited_b;
    std::vector<int32_t> touched_f;
    std::vector<int32_t> touched_b;

    void resize(size_t n) {
        dist_f.assign(n, std::numeric_limits<double>::max());
        dist_b.assign(n, std::numeric_limits<double>::max());
        parent_f.assign(n, -1);
        parent_b.assign(n, -1);
        visited_f.assign(n, false);
        visited_b.assign(n, false);
        touched_f.reserve(n / 100);
        touched_b.reserve(n / 100);
    }

    void cleanup() {
        for (int32_t v : touched_f) {
            dist_f[v] = std::numeric_limits<double>::max();
            parent_f[v] = -1;
            visited_f[v] = false;
        }
        touched_f.clear();

        for (int32_t v : touched_b) {
            dist_b[v] = std::numeric_limits<double>::max();
            parent_b[v] = -1;
            visited_b[v] = false;
        }
        touched_b.clear();
    }
};

using Graph = std::vector<GraphNode>;

Graph load_graph_from_binary(const std::string& filename);

void build_reverse_graph(const Graph& graph, Graph& rev_graph);

#endif //PITZ_GRAPH_HPP
