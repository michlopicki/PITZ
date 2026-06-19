#ifndef PITZ_BUILDER_HPP
#define PITZ_BUILDER_HPP
#include <osmium/handler.hpp>
#include "graph_struct.hpp"
#include <string>
#include <unordered_map>

class GraphBuilderHandler : public osmium::handler::Handler {
    Graph& graph;
    std::unordered_map<int64_t, int32_t> osm_to_internal;
    
public:
    explicit GraphBuilderHandler(Graph& g);

    int32_t get_or_create_node(int64_t osm_id, double lat, double lon);
    void way(const osmium::Way& way);
};

void build_graph_from_pbf(Graph& graph, const std::string& filename);

#endif //PITZ_BUILDER_HPP
