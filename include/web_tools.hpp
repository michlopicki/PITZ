#ifndef PITZ_WEB_HPP
#define PITZ_WEB_HPP

#include "graph_struct.hpp"
#include <vector>
#include <string>

void save_to_geojson(const std::vector<Node>& path, const std::string& filename);

#endif //PITZ_WEB_HPP
