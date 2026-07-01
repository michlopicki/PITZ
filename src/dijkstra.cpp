#include "dijkstra.hpp"
#include <iostream>
#include <limits>
#include <queue>
#include <algorithm>
#include "global.hpp"

// DIJKSTRA
std::vector<Node> run_dijkstra(const Graph& graph, int32_t start_node, int32_t end_node, RoutingState& state) {
    if (start_node == end_node) {
        return {{graph[start_node].lat, graph[start_node].lon}};
    }

    std::priority_queue<
        std::pair<double, int32_t>,
        std::vector<std::pair<double, int32_t>>,
        std::greater<std::pair<double, int32_t>>
    > pq;

    state.dist_f[start_node] = 0.0;
    state.touched_f.push_back(start_node);
    pq.push({0.0, start_node});

    while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();

        if (u == end_node) break;
        if (d > state.dist_f[u]) continue;
        state.visited_f[u] = true;

        for (const Edge& edge : graph[u].edges) {
            int32_t v = edge.target_id;
            double new_dist = state.dist_f[u] + edge.weight;

            if (new_dist < state.dist_f[v]) {
                if (state.dist_f[v] == std::numeric_limits<double>::max()) {
                    state.touched_f.push_back(v);
                }
                state.dist_f[v] = new_dist;
                state.parent_f[v] = u;
                pq.push({new_dist, v});
            }
        }
    }

    // ODTWARZANIE TRASY
    std::vector<Node> path;

    if (state.dist_f[end_node] == std::numeric_limits<double>::max()) {
        if (VERBOSE) std::cout << "Nie udało się znaleźć trasy pomiędzy punktami\n";
        state.cleanup();
        return path;
    }

    int32_t current = end_node;
    while (current != -1) {
        path.push_back({graph[current].lat, graph[current].lon});
        current = state.parent_f[current];
    }
    std::reverse(path.begin(), path.end());

    if (VERBOSE) std::cout << "Znaleziono trasę, długość: " << state.dist_f[end_node] / 1000.0 << " km\n";
    state.cleanup();
    return path;
}
