#ifndef PITZ_A_STAR_HPP
#define PITZ_A_STAR_HPP

#include "graph_struct.hpp"
#include <vector>
#include <cstdint>

std::vector<Node> run_a_star(const Graph& graph, int64_t start_node, int64_t end_node);

#endif //PITZ_A_STAR_HPP
