#ifndef PITZ_ALT_HPP
#define PITZ_ALT_HPP

#include "graph_struct.hpp"
#include <vector>
#include <cstdint>

struct LandmarkData {
    std::vector<int32_t> landmark_ids;
    // Płaskie tablice N * K
    std::vector<double> dist_to_landmark;
    std::vector<double> dist_from_landmark;
};

void preprocess_landmarks(const Graph& graph, LandmarkData& ld, int k_landmarks);

std::vector<Node> run_alt(const Graph& graph, const LandmarkData& ld, int32_t start_node, int32_t end_node, RoutingState& state);

#endif //PITZ_ALT_HPP
