#include "benchmark.hpp"
#include "dijkstra.hpp"
#include "a_star.hpp"
#include "alt.hpp"
#include "alt_active_ld.hpp"
#include "alt_bidir.hpp"
#include <iostream>
#include <iomanip>
#include <random>
#include <vector>

double time_of_algorithm(const std::function<void()>& algorithm) {
    auto start = std::chrono::high_resolution_clock::now();

    algorithm();

    auto stop = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> duration = stop - start;
    return duration.count();
}

void run_benchmark(const Graph& graph, const Graph& rev_graph, const LandmarkData& ld, int pairs_count) {
    std::mt19937 rng(1337); // stały seed
    std::uniform_int_distribution<int32_t> dist(0, graph.size() - 1);

    std::vector<std::pair<int32_t, int32_t>> pairs;
    pairs.reserve(pairs_count);

    // Losujemy węzły, które mają jakiekolwiek krawędzie
    while (pairs.size() < pairs_count) {
        int32_t u = dist(rng);
        int32_t v = dist(rng);
        if (u != v && !graph[u].edges.empty() && !graph[v].edges.empty()) {
            pairs.push_back({u, v});
        }
    }

    std::cout << "Rozpoczynam benchmark na " << pairs_count << " parach punktów...\n";

    double total_dijkstra = 0.0;
    double total_a_star = 0.0;
    double total_alt = 0.0;
    double total_alt_active = 0.0;
    double total_alt_bidir = 0.0;

    int completed = 0;

    for (const auto& p : pairs) {
        int32_t start_node = p.first;
        int32_t end_node = p.second;

        std::vector<Node> path;
        
        total_dijkstra += time_of_algorithm([&](){ path = run_dijkstra(graph, start_node, end_node); });
        total_a_star += time_of_algorithm([&](){ path = run_a_star(graph, start_node, end_node); });
        total_alt += time_of_algorithm([&](){ path = run_alt(graph, ld, start_node, end_node); });
        total_alt_active += time_of_algorithm([&](){ path = run_alt_active_ld(graph, ld, start_node, end_node, 4); });
        total_alt_bidir += time_of_algorithm([&](){ path = run_alt_bidir(graph, rev_graph, ld, start_node, end_node, 4); });

        completed++;
        if (completed % 5 == 0) {
            std::cout << completed << " / " << pairs_count << " ...\n";
        }
    }

    std::cout << "\nBenchmark zakończony. Wyniki:\n\n";

    double avg_dijkstra = (total_dijkstra / pairs_count) * 1000.0;
    double avg_a_star = (total_a_star / pairs_count) * 1000.0;
    double avg_alt = (total_alt / pairs_count) * 1000.0;
    double avg_alt_active = (total_alt_active / pairs_count) * 1000.0;
    double avg_alt_bidir = (total_alt_bidir / pairs_count) * 1000.0;

    double speedup_a_star = total_dijkstra / total_a_star;
    double speedup_alt = total_dijkstra / total_alt;
    double speedup_alt_active = total_dijkstra / total_alt_active;
    double speedup_alt_bidir = total_dijkstra / total_alt_bidir;

    std::cout << "| Algorithm    | Total Time (s) | Avg Time/Query (ms) | Speedup vs Dijkstra |\n";
    std::cout << "|--------------|----------------|---------------------|---------------------|\n";
    std::cout << std::fixed << std::setprecision(2) << std::left;
    std::cout << "| Dijkstra     | " << std::setw(14) << total_dijkstra   << " | " << std::setw(19) << avg_dijkstra   << " | 1.00                |\n";
    std::cout << "| A*           | " << std::setw(14) << total_a_star     << " | " << std::setw(19) << avg_a_star     << " | " << std::setw(18) << speedup_a_star << "  |\n";
    std::cout << "| ALT          | " << std::setw(14) << total_alt        << " | " << std::setw(19) << avg_alt        << " | " << std::setw(18) << speedup_alt    << "  |\n";
    std::cout << "| ALT (Active) | " << std::setw(14) << total_alt_active << " | " << std::setw(19) << avg_alt_active << " | " << std::setw(18) << speedup_alt_active << "  |\n";
    std::cout << "| ALT (Bidir)  | " << std::setw(14) << total_alt_bidir  << " | " << std::setw(19) << avg_alt_bidir  << " | " << std::setw(18) << speedup_alt_bidir  << "  |\n";
    std::cout << "\n";
}