#include "builder.hpp"
#include "graph_struct.hpp"
#include <osmium/io/any_input.hpp>
#include <osmium/visitor.hpp>
#include <osmium/geom/haversine.hpp>
#include <osmium/handler/node_locations_for_ways.hpp>
#include <osmium/index/map/sparse_mem_array.hpp>
#include <cstring>
#include <iostream>

GraphBuilderHandler::GraphBuilderHandler(Graph& g) : graph(g) {}

int32_t GraphBuilderHandler::get_or_create_node(int64_t osm_id, double lat, double lon) {
    auto it = osm_to_internal.find(osm_id);
    if (it != osm_to_internal.end()) {
        return it->second;
    }
    int32_t new_id = graph.size();
    osm_to_internal[osm_id] = new_id;
    graph.push_back({osm_id, lat, lon, {}});
    return new_id;
}

void GraphBuilderHandler::way(const osmium::Way& way) {
    const char* highway = way.tags().get_value_by_key("highway");
    if (!highway) return;

    bool is_oneway = false;
    bool reverse_oneway = false;

    const char* oneway = way.tags().get_value_by_key("oneway");
    if (oneway) {
        if (strcmp(oneway, "yes") == 0 || strcmp(oneway, "1") == 0) {
            is_oneway = true;
        } else if (strcmp(oneway, "-1") == 0) {
            is_oneway = true;
            reverse_oneway = true;
        }
    }

    const auto& nodes = way.nodes();
    if (nodes.size() < 2) return;

    for (size_t i = 0; i < nodes.size() - 1; ++i) {
        const auto& n1 = nodes[i];
        const auto& n2 = nodes[i + 1];

        if (!n1.location().valid() || !n2.location().valid()) continue;

        int32_t id1 = get_or_create_node(n1.ref(), n1.location().lat(), n1.location().lon());
        int32_t id2 = get_or_create_node(n2.ref(), n2.location().lat(), n2.location().lon());

        double dist = osmium::geom::haversine::distance(n1.location(), n2.location());

        if (!reverse_oneway) {
            graph[id1].edges.push_back({id2, dist});
        }
        if (!is_oneway || reverse_oneway) {
            graph[id2].edges.push_back({id1, dist});
        }
    }
}

void build_graph_from_pbf(Graph& graph, const std::string& filename) {
    try {
        graph.clear();
        osmium::io::Reader reader{filename, osmium::osm_entity_bits::node | osmium::osm_entity_bits::way};

        using IndexType = osmium::index::map::SparseMemArray<osmium::unsigned_object_id_type, osmium::Location>;
        IndexType index;

        osmium::handler::NodeLocationsForWays<IndexType> location_handler{index};

        GraphBuilderHandler routing_handler{graph};

        std::cout << "Budowanie grafu..." << std::endl;

        osmium::apply(reader, location_handler, routing_handler);

        reader.close();

        graph.shrink_to_fit();
        std::cout << "Gotowe. Wczytano skrzyżowań: " << graph.size() << std::endl;

    } catch (const std::exception& e) {
        std::cerr << "Błąd: " << e.what() << "\n";
    }
}
