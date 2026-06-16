#ifndef PITZ_BENCHMARK_H
#define PITZ_BENCHMARK_H

#include <chrono>
#include <functional>

double time_of_algorithm(const std::function<void()>&);

#endif //PITZ_BENCHMARK_H
