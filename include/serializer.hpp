#ifndef PITZ_SERIALIZER_HPP
#define PITZ_SERIALIZER_HPP
#include <string>
#include "graph_struct.hpp"
#include "alt.hpp"

void save_graph_to_binary(const Graph& graph, const std::string& filename);
void load_graph_from_binary(Graph& graph, const std::string& filename);

void save_landmarks_to_binary(const LandmarkData& ld, const std::string& filename);
bool load_landmarks_from_binary(LandmarkData& ld, const std::string& filename);

#endif //PITZ_SERIALIZER_HPP
