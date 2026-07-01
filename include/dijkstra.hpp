#ifndef PITZ_DIJKSTRA_HPP
#define PITZ_DIJKSTRA_HPP
#include "graph_struct.hpp"
#include <vector>

std::vector<Node> run_dijkstra(const Graph& graph, int32_t start_node, int32_t end_node, RoutingState& state);

#endif //PITZ_DIJKSTRA_HPP
