#include "alt_bidir.hpp"
#include "global.hpp"
#include <iostream>
#include <limits>
#include <queue>
#include <algorithm>
#include <tuple>
#include <cmath>

std::vector<Node> run_alt_bidir(const Graph& graph, const Graph& rev_graph, const LandmarkData& ld, int32_t start_node, int32_t end_node, int active_count) {
    if (start_node == end_node) {
        return {{graph[start_node].lat, graph[start_node].lon}};
    }

    size_t l_count = ld.landmark_ids.size();

    // Statyczny wybór aktywnych landmarków
    std::vector<std::pair<double, size_t>> candidates;
    for (size_t i = 0; i < l_count; ++i) {
        double d_s_L = ld.dist_to_landmark[start_node * l_count + i];
        double d_t_L = ld.dist_to_landmark[end_node * l_count + i];
        double bound_1 = 0.0;
        if (d_s_L != std::numeric_limits<double>::max() && d_t_L != std::numeric_limits<double>::max()) {
            bound_1 = d_s_L - d_t_L;
        }

        double d_L_t = ld.dist_from_landmark[end_node * l_count + i];
        double d_L_s = ld.dist_from_landmark[start_node * l_count + i];
        double bound_2 = 0.0;
        if (d_L_t != std::numeric_limits<double>::max() && d_L_s != std::numeric_limits<double>::max()) {
            bound_2 = d_L_t - d_L_s;
        }

        double bound = std::max(bound_1, bound_2);
        candidates.push_back({bound, i});
    }

    std::sort(candidates.rbegin(), candidates.rend());
    
    int actual_active = std::min((int)l_count, active_count);
    
    struct ActiveLM {
        size_t index;
        double dtL, dLt, dsL, dLs;
    };
    std::vector<ActiveLM> active_lms;
    active_lms.reserve(actual_active);
    for (int i = 0; i < actual_active; ++i) {
        size_t idx = candidates[i].second;
        active_lms.push_back({
            idx,
            ld.dist_to_landmark[end_node * l_count + idx],
            ld.dist_from_landmark[end_node * l_count + idx],
            ld.dist_to_landmark[start_node * l_count + idx],
            ld.dist_from_landmark[start_node * l_count + idx]
        });
    }

    // Funkcje heurystyczne
    auto pi_f = [&](int32_t u) -> double {
        if (u == end_node) return 0.0;
        double max_h = 0.0;
        for (const auto& alm : active_lms) {
            double duL = ld.dist_to_landmark[u * l_count + alm.index];
            if (duL != std::numeric_limits<double>::max() && alm.dtL != std::numeric_limits<double>::max()) {
                double diff = duL - alm.dtL;
                if (diff > max_h) max_h = diff;
            }
            double dLu = ld.dist_from_landmark[u * l_count + alm.index];
            if (alm.dLt != std::numeric_limits<double>::max() && dLu != std::numeric_limits<double>::max()) {
                double diff = alm.dLt - dLu;
                if (diff > max_h) max_h = diff;
            }
        }
        return max_h;
    };

    auto pi_b = [&](int32_t v) -> double {
        if (v == start_node) return 0.0;
        double max_h = 0.0;
        for (const auto& alm : active_lms) {
            double dvL = ld.dist_to_landmark[v * l_count + alm.index];
            if (alm.dsL != std::numeric_limits<double>::max() && dvL != std::numeric_limits<double>::max()) {
                double diff = alm.dsL - dvL;
                if (diff > max_h) max_h = diff;
            }
            double dLv = ld.dist_from_landmark[v * l_count + alm.index];
            if (dLv != std::numeric_limits<double>::max() && alm.dLs != std::numeric_limits<double>::max()) {
                double diff = dLv - alm.dLs;
                if (diff > max_h) max_h = diff;
            }
        }
        return max_h;
    };

    // Podejście Spójne
    double pi_b_t = pi_b(end_node);
    double pi_f_s = pi_f(start_node);

    auto p_f = [&](int32_t v) -> double {
        return 0.5 * (pi_f(v) - pi_b(v)) + 0.5 * pi_b_t;
    };

    auto p_b = [&](int32_t v) -> double {
        return 0.5 * (pi_b(v) - pi_f(v)) + 0.5 * pi_f_s;
    };

    // Dwukierunkowe wyszukiwanie
    size_t n_nodes = graph.size();
    std::vector<double> dist_f(n_nodes, std::numeric_limits<double>::max());
    std::vector<double> dist_b(n_nodes, std::numeric_limits<double>::max());
    std::vector<int32_t> parent_f(n_nodes, -1);
    std::vector<int32_t> parent_b(n_nodes, -1);
    std::vector<bool> visited_f(n_nodes, false);
    std::vector<bool> visited_b(n_nodes, false);

    std::priority_queue<
        std::tuple<double, double, int32_t>,
        std::vector<std::tuple<double, double, int32_t>>,
        std::greater<std::tuple<double, double, int32_t>>
    > q_f, q_b;

    dist_f[start_node] = 0.0;
    dist_b[end_node] = 0.0;

    double p_f_t = p_f(end_node);
    double p_b_t_val = p_b(end_node);

    q_f.push({p_f(start_node), 0.0, start_node});
    q_b.push({p_b_t_val, 0.0, end_node});

    double mu = std::numeric_limits<double>::max();
    int32_t best_u = -1;
    int32_t best_v = -1;

    while (!q_f.empty() && !q_b.empty()) {
        double key_f = std::get<0>(q_f.top());
        double key_b = std::get<0>(q_b.top());

        if (key_f + key_b >= mu + p_f_t + p_b_t_val) {
            break;
        }

        if (key_f < key_b) {
            auto [k, d, u] = q_f.top();
            q_f.pop();

            if (d > dist_f[u]) continue;
            visited_f[u] = true;

            for (const Edge& edge : graph[u].edges) {
                int32_t v = edge.target_id;
                double new_dist = d + edge.weight;

                if (new_dist < dist_f[v]) {
                    dist_f[v] = new_dist;
                    parent_f[v] = u;
                    q_f.push({new_dist + p_f(v), new_dist, v});
                }
                
                // Aktualizacja mu
                if (dist_b[v] != std::numeric_limits<double>::max()) {
                    double path_len = dist_f[u] + edge.weight + dist_b[v];
                    if (path_len < mu) {
                        mu = path_len;
                        best_u = u;
                        best_v = v;
                    }
                }
            }
        } else {
            auto [k, d, v] = q_b.top();
            q_b.pop();

            if (d > dist_b[v]) continue;
            visited_b[v] = true;

            for (const Edge& edge : rev_graph[v].edges) {
                int32_t u = edge.target_id;
                double new_dist = d + edge.weight;

                if (new_dist < dist_b[u]) {
                    dist_b[u] = new_dist;
                    parent_b[u] = v;
                    q_b.push({new_dist + p_b(u), new_dist, u});
                }

                // Aktualizacja mu
                if (dist_f[u] != std::numeric_limits<double>::max()) {
                    double path_len = dist_f[u] + edge.weight + dist_b[v];
                    if (path_len < mu) {
                        mu = path_len;
                        best_u = u;
                        best_v = v;
                    }
                }
            }
        }
    }

    std::vector<Node> path;
    if (mu == std::numeric_limits<double>::max() || best_u == -1 || best_v == -1) {
        if (VERBOSE) std::cout << "Nie udało się znaleźć trasy pomiędzy punktami\n";
        return path;
    }

    // Odtwarzanie trasy
    std::vector<Node> path_f;
    int32_t curr = best_u;
    while (curr != -1 && curr != start_node) {
        path_f.push_back({graph[curr].lat, graph[curr].lon});
        curr = parent_f[curr];
    }
    path_f.push_back({graph[start_node].lat, graph[start_node].lon});
    std::reverse(path_f.begin(), path_f.end());

    std::vector<Node> path_b;
    curr = best_v;
    while (curr != -1 && curr != end_node) {
        path_b.push_back({graph[curr].lat, graph[curr].lon});
        curr = parent_b[curr];
    }
    path_b.push_back({graph[end_node].lat, graph[end_node].lon});

    path = path_f;
    path.insert(path.end(), path_b.begin(), path_b.end());

    if (VERBOSE) std::cout << "Znaleziono trasę, długość: " << mu / 1000.0 << " km\n";
    return path;
}
