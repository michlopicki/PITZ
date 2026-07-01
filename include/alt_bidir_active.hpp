#ifndef PITZ_ALT_BIDIR_ACTIVE_HPP
#define PITZ_ALT_BIDIR_ACTIVE_HPP

#include "graph_struct.hpp"
#include "alt.hpp" // Dla LandmarkData
#include <vector>

std::vector<Node> run_alt_bidir_active(const Graph& graph, const Graph& rev_graph, const LandmarkData& ld, int32_t start_node, int32_t end_node, int active_count, RoutingState& state);

#endif //PITZ_ALT_BIDIR_ACTIVE_HPP
