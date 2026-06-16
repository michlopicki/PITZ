#include "benchmark.hpp"

double time_of_algorithm(const std::function<void()>& algorithm) {
    auto start = std::chrono::high_resolution_clock::now();

    algorithm();

    auto stop = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> duration = stop - start;
    return duration.count();
}