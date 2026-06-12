#ifndef PITZ_DIJKSTRA_HPP
#define PITZ_DIJKSTRA_HPP

#include "graph_struct.hpp"
#include <vector>
#include <cstdint>

std::vector<Node> run_dijkstra(const Graph& graph, int64_t start_node, int64_t end_node);

#endif //PITZ_DIJKSTRA_HPP
