#include "map_tools.hpp"
#include <cmath>
#include <limits>

// dystans pomiędzy dwoma punktami
double calculate_distance(double lat1, double lon1, double lat2, double lon2) {
    constexpr double R = 6371000.0; // Promień Ziemi
    constexpr double TO_RAD = M_PI / 180.0;

    double dLat = (lat2 - lat1) * TO_RAD;
    double dLon = (lon2 - lon1) * TO_RAD;

    double a = std::sin(dLat / 2) * std::sin(dLat / 2) +
               std::cos(lat1 * TO_RAD) * std::cos(lat2 * TO_RAD) *
               std::sin(dLon / 2) * std::sin(dLon / 2);

    double c = 2 * std::atan2(std::sqrt(a), std::sqrt(1 - a));
    return R * c;
}

// Funkcja szukająca najbliższego węzła (brut)
int64_t find_closest_node(const Graph& graph, double target_lat, double target_lon) {
    int64_t closest_id = -1;
    double min_distance = std::numeric_limits<double>::max();

    for (const auto& [node_id, node_data] : graph) {
        double dist = calculate_distance(target_lat, target_lon, node_data.lat, node_data.lon);

        if (dist < min_distance) {
            min_distance = dist;
            closest_id = node_id;
        }
    }

    return closest_id;
}