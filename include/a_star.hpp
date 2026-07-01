#ifndef PITZ_A_STAR_HPP
#define PITZ_A_STAR_HPP
#include "graph_struct.hpp"
#include <vector>

std::vector<Node> run_a_star(const Graph& graph, int32_t start_node, int32_t end_node, RoutingState& state);

#endif //PITZ_A_STAR_HPP
