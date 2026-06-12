#ifndef PITZ_BUILDER_HPP
#define PITZ_BUILDER_HPP
#include <osmium/handler.hpp>
#include "graph_struct.hpp"
#include <string>

// Handler do zamiany osm na Graph
class GraphBuilderHandler : public osmium::handler::Handler {
    Graph& graph;
public:
    explicit GraphBuilderHandler(Graph& g);

    void way(const osmium::Way& way);
};

void build_graph_from_pbf(Graph& graph, const std::string& filename);

#endif //PITZ_BUILDER_HPP
