#include "alt_active_ld.hpp"
#include "global.hpp"
#include <iostream>
#include <limits>
#include <queue>
#include <algorithm>
#include <tuple>

std::vector<Node> run_alt_active_ld(const Graph& graph, const LandmarkData& ld, int32_t start_node, int32_t end_node, int active_count, RoutingState& state) {
    if (start_node == end_node) {
        return {{graph[start_node].lat, graph[start_node].lon}};
    }

    std::priority_queue<
        std::tuple<double, double, int32_t>,
        std::vector<std::tuple<double, double, int32_t>>,
        std::greater<std::tuple<double, double, int32_t>>
    > pq;

    size_t n_nodes = graph.size();
    
    size_t l_count = ld.landmark_ids.size();

    // Wybór Aktywnych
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
    std::vector<size_t> active_indices;
    for (int i = 0; i < actual_active; ++i) {
        active_indices.push_back(candidates[i].second);
    }
    
    struct ActiveLM {
        size_t index;
        double d_t_L;
        double d_L_t;
    };
    std::vector<ActiveLM> active_lms;
    active_lms.reserve(actual_active);
    for (int i = 0; i < actual_active; ++i) {
        size_t idx = active_indices[i];
        double dtL = ld.dist_to_landmark[end_node * l_count + idx];
        double dLt = ld.dist_from_landmark[end_node * l_count + idx];
        active_lms.push_back({idx, dtL, dLt});
    }

    auto pi_f = [&](int32_t u) -> double {
        if (u == end_node) return 0.0;
        double max_h = 0.0;
        
        for (const auto& alm : active_lms) {
            double d_u_L = ld.dist_to_landmark[u * l_count + alm.index];
            if (d_u_L != std::numeric_limits<double>::max() && alm.d_t_L != std::numeric_limits<double>::max()) {
                double diff = d_u_L - alm.d_t_L;
                if (diff > max_h) max_h = diff;
            }

            double d_L_u = ld.dist_from_landmark[u * l_count + alm.index];
            if (alm.d_L_t != std::numeric_limits<double>::max() && d_L_u != std::numeric_limits<double>::max()) {
                double diff = alm.d_L_t - d_L_u;
                if (diff > max_h) max_h = diff;
            }
        }
        return max_h;
    };

    state.dist_f[start_node] = 0.0;
    state.touched_f.push_back(start_node);
    double start_h = pi_f(start_node);
    pq.push({start_h, 0.0, start_node});

    while (!pq.empty()) {
        auto [f, d, u] = pq.top();
        pq.pop();

        if (u == end_node) break;
        if (d > state.dist_f[u]) continue;
        state.visited_f[u] = true;

        for (const Edge& edge : graph[u].edges) {
            int32_t v = edge.target_id;
            double new_dist = state.dist_f[u] + edge.weight;

            if (new_dist < state.dist_f[v]) {
                if (state.dist_f[v] == std::numeric_limits<double>::max()) {
                    state.touched_f.push_back(v);
                }
                state.dist_f[v] = new_dist;
                state.parent_f[v] = u;
                
                double h = pi_f(v);
                pq.push({new_dist + h, new_dist, v});
            }
        }
    }

    std::vector<Node> path;
    if (state.dist_f[end_node] == std::numeric_limits<double>::max()) {
        if (VERBOSE) std::cout << "Nie udało się znaleźć trasy pomiędzy punktami\n";
        state.cleanup();
        return path;
    }

    int32_t current = end_node;
    while (current != -1) {
        path.push_back({graph[current].lat, graph[current].lon});
        current = state.parent_f[current];
    }
    std::reverse(path.begin(), path.end());

    if (VERBOSE) std::cout << "Znaleziono trasę, długość: " << state.dist_f[end_node] / 1000.0 << " km\n";
    state.cleanup();
    return path;
}
