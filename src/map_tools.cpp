#include "map_tools.hpp"
#include <cmath>
#include <limits>

double calculate_distance(double lat1, double lon1, double lat2, double lon2) {
    constexpr double R = 6371000.0;
    constexpr double TO_RAD = M_PI / 180.0;

    double dLat = (lat2 - lat1) * TO_RAD;
    double dLon = (lon2 - lon1) * TO_RAD;

    double a = std::sin(dLat / 2) * std::sin(dLat / 2) +
               std::cos(lat1 * TO_RAD) * std::cos(lat2 * TO_RAD) *
               std::sin(dLon / 2) * std::sin(dLon / 2);

    double c = 2 * std::atan2(std::sqrt(a), std::sqrt(1 - a));
    return R * c;
}

int32_t find_closest_node(const Graph& graph, double target_lat, double target_lon) {
    int32_t closest_id = -1;
    double min_distance = std::numeric_limits<double>::max();

    for (size_t i = 0; i < graph.size(); ++i) {
        double dist = calculate_distance(target_lat, target_lon, graph[i].lat, graph[i].lon);

        if (dist < min_distance) {
            min_distance = dist;
            closest_id = static_cast<int32_t>(i);
        }
    }

    return closest_id;
}

static uint64_t spread_bits(uint32_t w) {
    uint64_t x = w;
    x = (x | (x << 16)) & 0x0000FFFF0000FFFF;
    x = (x | (x <<  8)) & 0x00FF00FF00FF00FF;
    x = (x | (x <<  4)) & 0x0F0F0F0F0F0F0F0F;
    x = (x | (x <<  2)) & 0x3333333333333333;
    x = (x | (x <<  1)) & 0x5555555555555555;
    return x;
}

uint64_t get_z_order(double lat, double lon) {
    // Normalizacja do zakresu [0, 2^32 - 1]
    uint32_t x = static_cast<uint32_t>((lon + 180.0) / 360.0 * 4294967295.0);
    uint32_t y = static_cast<uint32_t>((lat + 90.0)  / 180.0 * 4294967295.0);
    return (spread_bits(y) << 1) | spread_bits(x);
}

#include <algorithm>
#include <iostream>

void reorder_graph_morton(Graph& graph) {
    if (graph.empty()) return;
    std::cout << "Reorganizacja węzłów algorytmem Morton Z-Curve...\n";

    size_t n = graph.size();
    std::vector<std::pair<uint64_t, int32_t>> z_values(n);

    for (size_t i = 0; i < n; ++i) {
        z_values[i] = {get_z_order(graph[i].lat, graph[i].lon), static_cast<int32_t>(i)};
    }

    std::sort(z_values.begin(), z_values.end());

    std::vector<int32_t> old_to_new(n);
    for (size_t new_id = 0; new_id < n; ++new_id) {
        old_to_new[z_values[new_id].second] = static_cast<int32_t>(new_id);
    }

    Graph new_graph(n);
    for (size_t new_id = 0; new_id < n; ++new_id) {
        int32_t old_id = z_values[new_id].second;
        new_graph[new_id] = std::move(graph[old_id]);
    }

    // Aktualizacja krawędzi
    for (size_t u = 0; u < n; ++u) {
        for (auto& edge : new_graph[u].edges) {
            edge.target_id = old_to_new[edge.target_id];
        }
    }

    graph = std::move(new_graph);
    std::cout << "Reorganizacja zakończona sukcesem.\n";
}