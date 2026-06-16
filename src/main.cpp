#include "graph_struct.hpp"
#include "builder.hpp"
#include "serializer.hpp"
#include "web_tools.hpp"
#include "map_tools.hpp"
#include "benchmark.hpp"
#include <iostream>
#include <filesystem>

#include "dijkstra.hpp"
#include "a_star.hpp"


int main() {
    std::string map = "malopolska";
    std::string pbf_file = "../data/" + map + ".osm.pbf";
    std::string bin_file = "../data/" + map + ".graph";
    std::string geojson_file = "../web/route.geojson";
    Graph my_graph;

    // PREPROCESSING PBF LUB ŁADOWANIE Z BIN
    if (std::filesystem::exists(bin_file)) {
        std::cout << "Wczytuję graf z pliku binarnego...\n";
        load_graph_from_binary(my_graph, bin_file);
    } else {
        std::cout << "Brak pliku binarnego. Buduję graf z PBF...\n";
        build_graph_from_pbf(my_graph, pbf_file);
        save_graph_to_binary(my_graph, bin_file);
    }


    // Znajdujemy ID węzłów
    int64_t start_id = find_closest_node(my_graph, 50.06143, 19.93736); // Rynek
    int64_t end_id = find_closest_node(my_graph, 49.98310, 20.05560);   // Wieliczka


    // NAJKÓRTSZA TRASA Z RYNKU DO WIELICZKI (z pomiarem czasu)
    std::vector<Node> path;
    double time;

    time = time_of_algorithm([&](){path = run_dijkstra(my_graph, start_id, end_id);});

    std::cout << "Czas wyliczenia najkrótszej trasy Dijkstra: " << time << " s\n";

    time = time_of_algorithm([&](){path = run_a_star(my_graph, start_id, end_id);});

    std::cout << "Czas wyliczenia najkrótszej trasy A*: " << time << " s\n";

        
    // Zapis do GeoJSON
    save_to_geojson(path, geojson_file);
    std::cout << "Trasa wyznaczona i zaktualizowana w przeglądarce.\n";

}
