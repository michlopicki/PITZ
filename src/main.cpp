#include "graph_struct.hpp"
#include "builder.hpp"
#include "serializer.hpp"
#include "web_tools.hpp"
#include "dijkstra.hpp"
#include "map_tools.hpp"
#include <iostream>
#include <filesystem>
#include <chrono>

int main() {
    std::string pbf_file = "../data/malopolska.osm.pbf";
    std::string bin_file = "../data/malopolska.graph";
    std::string geojson_file = "../web/route.geojson";
    Graph my_graph;

    // PREPROCESSING PBF LUB ŁADOWANIE Z BIN
    if (std::filesystem::exists(bin_file)) {
        load_graph_from_binary(my_graph, bin_file);
    } else {
        std::cout << "Brak pliku binarnego. Buduję graf z PBF...\n";
        build_graph_from_pbf(my_graph, pbf_file);
        save_graph_to_binary(my_graph, bin_file);
    }


    // Znajdujemy ID węzłów
    int64_t start_id = find_closest_node(my_graph, 50.06143, 19.93736); // Rynek
    int64_t end_id = find_closest_node(my_graph, 49.98310, 20.05560);   // Wieliczka

    // pomiar czasu
    auto start = std::chrono::high_resolution_clock::now();

    // NAJKÓRTSZA TRASA Z RYNKU DO WIELICZKI
    auto path = run_dijkstra(my_graph, start_id, end_id);

    auto stop = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> duration = stop - start;
    std::cout << "Czas wyliczenia najkrótszej trasy Dijkstra: " << duration.count() << " s\n";

        
    // Zapis do GeoJSON
    save_to_geojson(path, geojson_file);
    std::cout << "Trasa wyznaczona i zaktualizowana w przeglądarce.\n";

}