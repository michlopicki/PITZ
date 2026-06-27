#include "serializer.hpp"
#include <fstream>
#include <iostream>

// ZAPIS DO PLIKU
void save_graph_to_binary(const Graph& graph, const std::string& filename) {
    std::ofstream file(filename, std::ios::binary);

    size_t graph_size = graph.size();
    file.write(reinterpret_cast<const char*>(&graph_size), sizeof(graph_size));

    for (const auto& node_data : graph) {
        file.write(reinterpret_cast<const char*>(&node_data.osm_id), sizeof(int64_t));
        file.write(reinterpret_cast<const char*>(&node_data.lat), sizeof(double));
        file.write(reinterpret_cast<const char*>(&node_data.lon), sizeof(double));

        size_t edges_count = node_data.edges.size();
        file.write(reinterpret_cast<const char*>(&edges_count), sizeof(size_t));

        if (edges_count > 0) {
            file.write(reinterpret_cast<const char*>(node_data.edges.data()), edges_count * sizeof(Edge));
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

    graph.resize(graph_size);
    for (size_t i = 0; i < graph_size; ++i) {
        file.read(reinterpret_cast<char*>(&graph[i].osm_id), sizeof(int64_t));
        file.read(reinterpret_cast<char*>(&graph[i].lat), sizeof(double));
        file.read(reinterpret_cast<char*>(&graph[i].lon), sizeof(double));

        size_t edges_count;
        file.read(reinterpret_cast<char*>(&edges_count), sizeof(size_t));

        if (edges_count > 0) {
            graph[i].edges.resize(edges_count);
            file.read(reinterpret_cast<char*>(graph[i].edges.data()), edges_count * sizeof(Edge));
        }
    }
    file.close();
    std::cout << "Wczytano graf z pliku\n";
}

// ZAPIS LANDMARKÓW
void save_landmarks_to_binary(const LandmarkData& ld, const std::string& filename) {
    std::ofstream file(filename, std::ios::binary);

    size_t l_count = ld.landmark_ids.size();
    file.write(reinterpret_cast<const char*>(&l_count), sizeof(l_count));
    
    if (l_count > 0) {
        file.write(reinterpret_cast<const char*>(ld.landmark_ids.data()), l_count * sizeof(int32_t));
    }

    size_t dists_size = ld.dist_to_landmark.size();
    file.write(reinterpret_cast<const char*>(&dists_size), sizeof(dists_size));

    if (dists_size > 0) {
        file.write(reinterpret_cast<const char*>(ld.dist_to_landmark.data()), dists_size * sizeof(double));
        file.write(reinterpret_cast<const char*>(ld.dist_from_landmark.data()), dists_size * sizeof(double));
    }

    file.close();
    std::cout << "Zserializowano dane landmarków do pliku: " << filename << "\n";
}

// ODCZYT LANDMARKÓW
bool load_landmarks_from_binary(LandmarkData& ld, const std::string& filename) {
    std::ifstream file(filename, std::ios::binary);
    if (!file.is_open()) return false;

    size_t l_count;
    if (!file.read(reinterpret_cast<char*>(&l_count), sizeof(l_count))) return false;

    ld.landmark_ids.resize(l_count);
    if (l_count > 0) {
        file.read(reinterpret_cast<char*>(ld.landmark_ids.data()), l_count * sizeof(int32_t));
    }

    size_t dists_size;
    file.read(reinterpret_cast<char*>(&dists_size), sizeof(dists_size));

    ld.dist_to_landmark.resize(dists_size);
    ld.dist_from_landmark.resize(dists_size);

    if (dists_size > 0) {
        file.read(reinterpret_cast<char*>(ld.dist_to_landmark.data()), dists_size * sizeof(double));
        file.read(reinterpret_cast<char*>(ld.dist_from_landmark.data()), dists_size * sizeof(double));
    }

    file.close();
    std::cout << "Wczytano landmarki z pliku!\n";
    return true;
}

void build_reverse_graph(const Graph& graph, Graph& rev_graph) {
    size_t n = graph.size();
    rev_graph.clear();
    rev_graph.resize(n);
    
    // Kopiujemy węzły
    for (size_t i = 0; i < n; ++i) {
        rev_graph[i].osm_id = graph[i].osm_id;
        rev_graph[i].lat = graph[i].lat;
        rev_graph[i].lon = graph[i].lon;
    }
    
    // Odwracamy krawędzie
    for (size_t u = 0; u < n; ++u) {
        for (const Edge& edge : graph[u].edges) {
            rev_graph[edge.target_id].edges.push_back({
                static_cast<int32_t>(u),
                edge.weight
            });
        }
    }
}