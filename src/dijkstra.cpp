#include "dijkstra.hpp"
#include <iostream>
#include <limits>
#include <queue>
#include <algorithm>
#include "global.hpp"

// DIJKSTRA
std::vector<Node> run_dijkstra(const Graph& graph, int32_t start_node, int32_t end_node) {
    std::priority_queue<
        std::pair<double, int32_t>,
        std::vector<std::pair<double, int32_t>>,
        std::greater<std::pair<double, int32_t>>
    > pq;

    std::vector<double> distances(graph.size(), std::numeric_limits<double>::max());
    std::vector<int32_t> previous(graph.size(), -1);

    distances[start_node] = 0.0;
    pq.push({0.0, start_node});

    while (!pq.empty()) {
        auto [current_dist, current_node] = pq.top();
        pq.pop();

        if (current_node == end_node) break;
        if (current_dist > distances[current_node]) continue;

        for (const Edge& edge : graph[current_node].edges) {
            double new_dist = current_dist + edge.weight;

            if (new_dist < distances[edge.target_id]) {
                distances[edge.target_id] = new_dist;
                previous[edge.target_id] = current_node;
                pq.push({new_dist, edge.target_id});
            }
        }
    }

    // ODTWARZANIE TRASY
    std::vector<Node> path;

    if (distances[end_node] == std::numeric_limits<double>::max()) {
        if (VERBOSE) std::cout << "Nie udało się znaleźć trasy pomiędzy punktami\n";
        return path;
    }

    int32_t current = end_node;
    while (current != start_node) {
        path.push_back({graph[current].lat, graph[current].lon});
        current = previous[current];
    }
    path.push_back({graph[start_node].lat, graph[start_node].lon});
    std::reverse(path.begin(), path.end());

    if (VERBOSE) std::cout << "Znaleziono trasę, długość: " << distances[end_node] / 1000.0 << " km\n";
    return path;
}
