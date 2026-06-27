#include "alt.hpp"
#include <iostream>
#include <limits>
#include <queue>
#include <algorithm>
#include <random>
#include <tuple>
#include "map_tools.hpp"
#include "global.hpp"

void preprocess_landmarks(const Graph& graph, LandmarkData& ld, int k_landmarks) {
    if (VERBOSE) std::cout << "Rozpoczynam preprocessing Landmarków ALT...\n";
    ld.landmark_ids.clear();
    ld.dist_to_landmark.clear();
    ld.dist_from_landmark.clear();

    if (graph.empty()) return;

    // Wybór stałych landmarków na obwodzie Polski (landmarki.png)
    std::vector<std::pair<double, double>> landmark_coords = {
        {51.9509, 14.7293}, // Gubin
        {54.3584, 19.6824}, // Frombork
        {54.3140, 21.6559}, // Rudziszki
        {54.3002, 23.1098}, // Budzisko
        {53.5101, 23.6491}, // Kuźnica
        {52.0765, 23.6222}, // Terespol
        {50.2829, 23.5798}, // Hrebenne
        {49.1052, 22.6492}, // Ustrzyki Górne
        {49.3009, 20.9365}, // Leluchów
        {49.5038, 18.9733}, // Zwardoń
        {50.1073, 16.6956}, // Boboszów
        {50.8856, 14.8326}, // Porajów
        {52.6163, 14.6279}, // Kostrzyn nad Odrą
        {53.8270, 14.3357}, // Świnoujście
        {54.5382, 16.5412}, // Jarosławiec
        {54.7901, 18.4087}  // Władysławowo
    };

    for (const auto& coord : landmark_coords) {
        int32_t node_id = find_closest_node(graph, coord.first, coord.second);
        if (node_id != -1) {
            ld.landmark_ids.push_back(node_id);
        }
    }

    // Wybór losowych landmarków
    std::vector<int32_t> all_nodes;
    all_nodes.reserve(graph.size());
    for (size_t i = 0; i < graph.size(); ++i) {
        all_nodes.push_back(i);
    }

    std::mt19937 rng(42);
    std::shuffle(all_nodes.begin(), all_nodes.end(), rng);

    for (int i = 0; i < k_landmarks && i < all_nodes.size(); ++i) {
        ld.landmark_ids.push_back(all_nodes[i]);
    }

    size_t l_count = ld.landmark_ids.size();
    size_t n_nodes = graph.size();

    // Płaskie wektory odległości N*K
    ld.dist_to_landmark.assign(n_nodes * l_count, std::numeric_limits<double>::max());
    ld.dist_from_landmark.assign(n_nodes * l_count, std::numeric_limits<double>::max());

    // Odwrócony graf (też jako wektor wektorów krawędzi)
    std::vector<std::vector<Edge>> reverse_graph(n_nodes);
    for (size_t u = 0; u < n_nodes; ++u) {
        for (const Edge& edge : graph[u].edges) {
            reverse_graph[edge.target_id].push_back({static_cast<int32_t>(u), edge.weight});
        }
    }

    // Dijkstra od i do każdego Landmarku
    for (size_t i = 0; i < l_count; ++i) {
        int32_t L = ld.landmark_ids[i];
        if (VERBOSE) std::cout << "Wyliczanie najkrótszych ścieżek dla Landmarku " << (i+1) << "/" << l_count << "...\n";

        // DIJKSTRA z landmarku (forward)
        {
            std::priority_queue<
                std::pair<double, int32_t>,
                std::vector<std::pair<double, int32_t>>,
                std::greater<std::pair<double, int32_t>>
            > pq;

            ld.dist_from_landmark[L * l_count + i] = 0.0;
            pq.push({0.0, L});

            while (!pq.empty()) {
                auto [current_dist, current_node] = pq.top();
                pq.pop();

                if (current_dist > ld.dist_from_landmark[current_node * l_count + i]) continue;

                for (const Edge& edge : graph[current_node].edges) {
                    double new_dist = current_dist + edge.weight;
                    if (new_dist < ld.dist_from_landmark[edge.target_id * l_count + i]) {
                        ld.dist_from_landmark[edge.target_id * l_count + i] = new_dist;
                        pq.push({new_dist, edge.target_id});
                    }
                }
            }
        }

        // DIJKSTRA do landmarku (backward)
        {
            std::priority_queue<
                std::pair<double, int32_t>,
                std::vector<std::pair<double, int32_t>>,
                std::greater<std::pair<double, int32_t>>
            > pq;

            ld.dist_to_landmark[L * l_count + i] = 0.0;
            pq.push({0.0, L});

            while (!pq.empty()) {
                auto [current_dist, current_node] = pq.top();
                pq.pop();

                if (current_dist > ld.dist_to_landmark[current_node * l_count + i]) continue;

                for (const Edge& edge : reverse_graph[current_node]) {
                    double new_dist = current_dist + edge.weight;
                    if (new_dist < ld.dist_to_landmark[edge.target_id * l_count + i]) {
                        ld.dist_to_landmark[edge.target_id * l_count + i] = new_dist;
                        pq.push({new_dist, edge.target_id});
                    }
                }
            }
        }
    }
    if (VERBOSE) std::cout << "Preprocessing ALT zakończony\n";
}

std::vector<Node> run_alt(const Graph& graph, const LandmarkData& ld, int32_t start_node, int32_t end_node) {
    std::priority_queue<
        std::tuple<double, double, int32_t>,
        std::vector<std::tuple<double, double, int32_t>>,
        std::greater<std::tuple<double, double, int32_t>>
    > pq;

    size_t n_nodes = graph.size();
    std::vector<double> distances(n_nodes, std::numeric_limits<double>::max());
    std::vector<int32_t> previous(n_nodes, -1);
    
    size_t l_count = ld.landmark_ids.size();

    struct StandardLM {
        double d_t_L;
        double d_L_t;
    };
    std::vector<StandardLM> std_lms(l_count);
    for (size_t i = 0; i < l_count; ++i) {
        std_lms[i].d_t_L = ld.dist_to_landmark[end_node * l_count + i];
        std_lms[i].d_L_t = ld.dist_from_landmark[end_node * l_count + i];
    }

    auto get_heuristic = [&](int32_t u) -> double {
        if (u == end_node) return 0.0;
        double max_h = 0.0;
        for (size_t i = 0; i < l_count; ++i) {
            double d_u_L = ld.dist_to_landmark[u * l_count + i];
            if (d_u_L != std::numeric_limits<double>::max() && std_lms[i].d_t_L != std::numeric_limits<double>::max()) {
                double diff = d_u_L - std_lms[i].d_t_L;
                if (diff > max_h) max_h = diff;
            }

            double d_L_u = ld.dist_from_landmark[u * l_count + i];
            if (std_lms[i].d_L_t != std::numeric_limits<double>::max() && d_L_u != std::numeric_limits<double>::max()) {
                double diff = std_lms[i].d_L_t - d_L_u;
                if (diff > max_h) max_h = diff;
            }
        }
        return max_h;
    };

    distances[start_node] = 0.0;
    double start_h = get_heuristic(start_node);
    pq.push({start_h, 0.0, start_node});

    while (!pq.empty()) {
        auto [cost_function, current_dist, current_node] = pq.top();
        pq.pop();

        if (current_node == end_node) break;
        if (current_dist > distances[current_node]) continue;

        for (const Edge& edge : graph[current_node].edges) {
            double new_dist = current_dist + edge.weight;

            if (new_dist < distances[edge.target_id]) {
                distances[edge.target_id] = new_dist;
                previous[edge.target_id] = current_node;
                
                double h_heuristic = get_heuristic(edge.target_id);
                double new_cost_f = new_dist + h_heuristic;
                
                pq.push({new_cost_f, new_dist, edge.target_id});
            }
        }
    }

    std::vector<Node> path;
    if (distances[end_node] == std::numeric_limits<double>::max()) {
        if (VERBOSE) std::cout << "Nie udało się znaleźć trasy pomiędzy punktami\n";
        return path;
    }

    int32_t current = end_node;
    while (current != start_node) {
        path.push_back({graph[current].lat, graph[current].lon});
        current = previous[current];
    }
    path.push_back({graph[start_node].lat, graph[start_node].lon});
    std::reverse(path.begin(), path.end());

    if (VERBOSE) std::cout << "Znaleziono trasę, długość: " << distances[end_node] / 1000.0 << " km\n";
    return path;
}
