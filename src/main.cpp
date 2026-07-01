#include "graph_struct.hpp"
#include "builder.hpp"
#include "serializer.hpp"
#include "web_tools.hpp"
#include "map_tools.hpp"
#include "benchmark.hpp"
#include "global.hpp"
#include <iostream>
#include <filesystem>
#include <string>

#include "dijkstra.hpp"
#include "a_star.hpp"
#include "alt.hpp"
#include "alt_active_ld.hpp"
#include "alt_bidir.hpp"
#include "alt_bidir_active.hpp"

int main(int argc, char* argv[]) {
    bool benchmark_arg = false;
    VERBOSE = false;

    // Przetwarzanie argumentów
    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "--benchmark") {
            benchmark_arg = true;
        } else if (arg == "--verbose") {
            VERBOSE = true;
        }
    }

    std::string map = "poland";
    std::string pbf_file = "../data/" + map + ".osm.pbf";
    std::string bin_file = "../data/" + map + ".graph";
    std::string lm_file  = "../data/" + map + ".landmarks";
    std::string geojson_file = "../web/route.geojson";
    Graph my_graph;
    LandmarkData my_landmarks;

    // PREPROCESSING PBF LUB ŁADOWANIE Z BIN
    if (std::filesystem::exists(bin_file)) {
        std::cout << "Wczytuję graf z pliku binarnego...\n";
        load_graph_from_binary(my_graph, bin_file);
    } else {
        std::cout << "Brak pliku binarnego. Buduję graf z PBF...\n";
        build_graph_from_pbf(my_graph, pbf_file);
        reorder_graph_morton(my_graph);
        save_graph_to_binary(my_graph, bin_file);
    }
    
    Graph rev_graph;
    std::cout << "Buduję graf odwrotny...\n";
    build_reverse_graph(my_graph, rev_graph);

    // PREPROCESSING LUB ŁADOWANIE LANDMARKÓW
    if (std::filesystem::exists(lm_file)) {
        std::cout << "Wczytuję landmarki z pliku binarnego...\n";
        load_landmarks_from_binary(my_landmarks, lm_file);
    } else {
        std::cout << "Brak pliku z landmarkami. Wykonuje preprocessing...\n";
        preprocess_landmarks(my_graph, my_landmarks, 16);
        save_landmarks_to_binary(my_landmarks, lm_file);
    }

    RoutingState state;
    state.resize(my_graph.size());

    // BENCHMARK?
    if (benchmark_arg) {
        run_benchmark(my_graph, rev_graph, my_landmarks, state, 1000);
        return 0;
    }

    // Znajdujemy ID węzłów
    int32_t start_id = find_closest_node(my_graph, 50.06143, 19.93736); // Rynek
    int32_t end_id = find_closest_node(my_graph, 54.796060, 18.115857);   // Odargowo

    if (start_id == -1 || end_id == -1) {
        std::cerr << "Nie znaleziono węzłów początkowych!\n";
        return 1;
    }

    // NAJKÓRTSZA TRASA Z RYNKU DO ODARGOWA (z pomiarem czasu)
    std::vector<Node> path;
    double time;

    time = time_of_algorithm([&](){path = run_dijkstra(my_graph, start_id, end_id, state);});
    std::cout << "Czas wyliczenia najkrótszej trasy Dijkstra: " << time << " s\n";

    time = time_of_algorithm([&](){path = run_a_star(my_graph, start_id, end_id, state);});
    std::cout << "Czas wyliczenia najkrótszej trasy A*: " << time << " s\n";

    time = time_of_algorithm([&](){path = run_alt(my_graph, my_landmarks, start_id, end_id, state);});
    std::cout << "Czas wyliczenia najkrótszej trasy ALT: " << time << " s\n";

    time = time_of_algorithm([&](){path = run_alt_active_ld(my_graph, my_landmarks, start_id, end_id, 4, state);});
    std::cout << "Czas wyliczenia najkrótszej trasy ALT (Active): " << time << " s\n";

    time = time_of_algorithm([&](){ path = run_alt_bidir(my_graph, rev_graph, my_landmarks, start_id, end_id, state); });
    std::cout << "Czas wyliczenia najkrótszej trasy ALT (Bidir): " << time << " s\n";

    time = time_of_algorithm([&](){ path = run_alt_bidir_active(my_graph, rev_graph, my_landmarks, start_id, end_id, 4, state); });
    std::cout << "Czas wyliczenia najkrótszej trasy ALT (Bidir & Active): " << time << " s\n";

    // Zapis do GeoJSON
    save_to_geojson(path, geojson_file);
    std::cout << "Trasa wyznaczona i zaktualizowana w przeglądarce.\n";

    return 0;
}
