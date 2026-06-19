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