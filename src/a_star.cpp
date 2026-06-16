#include "a_star.hpp"
#include <iostream>
#include <limits>
#include <queue>
#include <algorithm>
#include <unordered_map>
#include "map_tools.hpp"

std::vector<Node> run_a_star(const Graph& graph, int64_t start_node, int64_t end_node) {
    std::priority_queue<
        std::tuple<double, double, int64_t>,
        std::vector<std::tuple<double, double, int64_t>>,
        std::greater<std::tuple<double, double, int64_t>>
    > pq;

    std::unordered_map<int64_t, double> distances;
    std::unordered_map<int64_t, int64_t> previous;
    for (const auto& pair : graph)
        distances[pair.first] = std::numeric_limits<double>::max();


    distances[start_node] = 0.0;
    pq.push({0.0, 0.0, start_node});

    while (!pq.empty()) {
        auto [cost_function, current_dist, current_node] = pq.top();
        pq.pop();

        if (current_node == end_node) break;
        if (current_dist > distances[current_node]) continue;

        if (graph.find(current_node) != graph.end()) {
            for (const Edge& edge : graph.at(current_node).edges) {
                double new_dist = current_dist + edge.weight;

                if (new_dist < distances[edge.target_id]) {
                    distances[edge.target_id] = new_dist;
                    previous[edge.target_id] = current_node;
                    double h_heuristic = calculate_distance(
                        graph.at(edge.target_id).lat, graph.at(edge.target_id).lon,
                        graph.at(end_node).lat, graph.at(end_node).lon
                    );
                    double new_cost_f = new_dist + h_heuristic;
                    pq.push({new_cost_f, new_dist, edge.target_id});
                }
            }
        }
    }

    // ODTWARZANIE TRASY
    std::vector<Node> path;

    if (distances[end_node] == std::numeric_limits<double>::max()) {
        std::cout << "Nie udało się znaleźć trasy pomiędzy punktami\n";
        return path;
    }

    int64_t current = end_node;
    while (current != start_node) {
        path.push_back({graph.at(current).lat, graph.at(current).lon});
        current = previous[current];
    }
    path.push_back({graph.at(start_node).lat, graph.at(start_node).lon});
    std::reverse(path.begin(), path.end());

    std::cout << "Znaleziono trasę, długość: " << distances[end_node] / 1000.0 << " km\n";
    return path;
}
