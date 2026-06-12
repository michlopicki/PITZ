#include "serializer.hpp"
#include <fstream>
#include <iostream>

// ZAPIS DO PLIKU
void save_graph_to_binary(const Graph& graph, const std::string& filename) {
    std::ofstream file(filename, std::ios::binary);

    size_t graph_size = graph.size();
    file.write(reinterpret_cast<const char*>(&graph_size), sizeof(graph_size));

    for (const auto& [node_id, node_data] : graph) {
        file.write(reinterpret_cast<const char*>(&node_id), sizeof(node_id));
        file.write(reinterpret_cast<const char*>(&node_data.lat), sizeof(node_data.lat));
        file.write(reinterpret_cast<const char*>(&node_data.lon), sizeof(node_data.lon));

        size_t edges_count = node_data.edges.size();
        file.write(reinterpret_cast<const char*>(&edges_count), sizeof(edges_count));

        if (edges_count > 0) {
            file.write(reinterpret_cast<const char*>(node_data.edges.data()), 
                       edges_count * sizeof(Edge));
        }
    }
    file.close();
    std::cout << "Zserializowano graf do pliku: " << filename << "\n";
}

// ODCZYT Z PLIKU
void load_graph_from_binary(Graph& graph, const std::string& filename) {
    std::ifstream file(filename, std::ios::binary);
    
    size_t graph_size;
    file.read(reinterpret_cast<char*>(&graph_size), sizeof(graph_size));

    for (size_t i = 0; i < graph_size; ++i) {
        int64_t node_id;
        GraphNode node_data;
        size_t edges_count;

        file.read(reinterpret_cast<char*>(&node_id), sizeof(node_id));
        file.read(reinterpret_cast<char*>(&node_data.lat), sizeof(node_data.lat));
        file.read(reinterpret_cast<char*>(&node_data.lon), sizeof(node_data.lon));
        file.read(reinterpret_cast<char*>(&edges_count), sizeof(edges_count));

        if (edges_count > 0) {
            node_data.edges.resize(edges_count);
            file.read(reinterpret_cast<char*>(node_data.edges.data()), 
                      edges_count * sizeof(Edge));
        }
        
        graph[node_id] = std::move(node_data);
    }
    file.close();
    std::cout << "Wczytano graf z pliku\n";
}