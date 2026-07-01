#ifndef PITZ_MAP_TOOLS_HPP
#define PITZ_MAP_TOOLS_HPP

#include "graph_struct.hpp"
#include <cstdint>

double calculate_distance(double lat1, double lon1, double lat2, double lon2);
int32_t find_closest_node(const Graph& graph, double target_lat, double target_lon);

uint64_t get_z_order(double lat, double lon);
void reorder_graph_morton(Graph& graph);

#endif //PITZ_MAP_TOOLS_HPP
