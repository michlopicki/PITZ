#include "alt_bidir_active.hpp"
#include "global.hpp"
#include <iostream>
#include <limits>
#include <queue>
#include <algorithm>
#include <tuple>
#include <cmath>

std::vector<Node> run_alt_bidir_active(const Graph& graph, const Graph& rev_graph, const LandmarkData& ld, int32_t start_node, int32_t end_node, int active_count, RoutingState& state) {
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

    // Inicjalizacja dwukierunkowego wyszukiwania
    
    std::priority_queue<
        std::tuple<double, double, int32_t>,
        std::vector<std::tuple<double, double, int32_t>>,
        std::greater<std::tuple<double, double, int32_t>>
    > q_f, q_b;

    state.dist_f[start_node] = 0.0;
    state.touched_f.push_back(start_node);
    state.dist_b[end_node] = 0.0;
    state.touched_b.push_back(end_node);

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

            if (state.visited_f[u]) continue;
            state.visited_f[u] = true;

            if (state.visited_b[u]) {
                double path_len = state.dist_f[u] + state.dist_b[u];
                if (path_len < mu) {
                    mu = path_len;
                    best_u = u;
                    best_v = u;
                }
            }

            for (const Edge& edge : graph[u].edges) {
                int32_t v = edge.target_id;
                double new_dist = d + edge.weight;

                if (new_dist < state.dist_f[v]) {
                    if (state.dist_f[v] == std::numeric_limits<double>::max()) {
                        state.touched_f.push_back(v);
                    }
                    state.dist_f[v] = new_dist;
                    state.parent_f[v] = u;
                    q_f.push({new_dist + p_f(v), new_dist, v});
                }
            }
        } else {
            auto [k, d, v] = q_b.top();
            q_b.pop();

            if (state.visited_b[v]) continue;
            state.visited_b[v] = true;

            if (state.visited_f[v]) {
                double path_len = state.dist_f[v] + state.dist_b[v];
                if (path_len < mu) {
                    mu = path_len;
                    best_u = v;
                    best_v = v;
                }
            }

            for (const Edge& edge : rev_graph[v].edges) {
                int32_t u = edge.target_id;
                double new_dist = d + edge.weight;

                if (new_dist < state.dist_b[u]) {
                    if (state.dist_b[u] == std::numeric_limits<double>::max()) {
                        state.touched_b.push_back(u);
                    }
                    state.dist_b[u] = new_dist;
                    state.parent_b[u] = v;
                    q_b.push({new_dist + p_b(u), new_dist, u});
                }
            }
        }
    }

    std::vector<Node> path;
    if (mu == std::numeric_limits<double>::max() || best_u == -1 || best_v == -1) {
        if (VERBOSE) std::cout << "Nie udało się znaleźć trasy pomiędzy punktami\n";
        state.cleanup();
        return path;
    }

    // Odtwarzanie ścieżki
    std::vector<Node> path_f;
    int32_t curr = best_u;
    while (curr != -1) {
        path_f.push_back({graph[curr].lat, graph[curr].lon});
        curr = state.parent_f[curr];
    }
    std::reverse(path_f.begin(), path_f.end());

    std::vector<Node> path_b;
    curr = state.parent_b[best_v];
    while (curr != -1) {
        path_b.push_back({graph[curr].lat, graph[curr].lon});
        curr = state.parent_b[curr];
    }

    path = path_f;
    path.insert(path.end(), path_b.begin(), path_b.end());

    if (VERBOSE) std::cout << "Znaleziono trasę, długość: " << mu / 1000.0 << " km\n";
    state.cleanup();
    return path;
}
