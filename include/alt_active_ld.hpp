#ifndef PITZ_ALT_ACTIVE_LD_HPP
#define PITZ_ALT_ACTIVE_LD_HPP

#include "graph_struct.hpp"
#include "alt.hpp"
#include <vector>

std::vector<Node> run_alt_active_ld(const Graph& graph, const LandmarkData& ld, int32_t start_node, int32_t end_node, int active_count, RoutingState& state);

#endif //PITZ_ALT_ACTIVE_LD_HPP
