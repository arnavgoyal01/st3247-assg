#ifndef SIMULATION_RESULT_H
#define SIMULATION_RESULT_H

#include <algorithm>
#include <chrono>
#include <fstream>
#include <iostream>
#include <numeric>
#include <random>
#include <unordered_set>
#include <vector>

struct SimulationResult {
  std::vector<double> infected_fraction;
  std::vector<long long> rewire_counts;
  std::vector<long long> degree_histogram;
};

/**
 * Runs a single simulation replicate.
 */
SimulationResult simulate(double beta, double gamma, double rho, int N,
                          double p_edge, int n_infected0, int T, int repl);
#endif // !SIMULATION_RESULT_H
