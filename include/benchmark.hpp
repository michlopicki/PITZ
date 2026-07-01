#ifndef PITZ_BENCHMARK_HPP
#define PITZ_BENCHMARK_HPP

#include "graph_struct.hpp"
#include "alt.hpp"
#include <chrono>
#include <functional>

double time_of_algorithm(const std::function<void()>& algorithm);
void run_benchmark(const Graph& graph, const Graph& rev_graph, const LandmarkData& ld, RoutingState& state, int num_queries = 100);

#endif //PITZ_BENCHMARK_HPP
