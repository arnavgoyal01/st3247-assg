#include "SimulationResult.h"

/**
 * Runs a single simulation replicate.
 */
SimulationResult simulate(double beta, double gamma, double rho, int N,
                          double p_edge, int n_infected0, int T, int repl) {
  // Network Setup
  std::vector<std::unordered_set<int>> neighbors(N);

  // Initialize RNG once per simulation
  std::random_device rd;
  std::mt19937 rng(rd());
  std::uniform_real_distribution<double> dist(0.0, 1.0);
  std::uniform_int_distribution<int> node_dist(0, N - 1);

  for (int i = 0; i < N; ++i) {
    for (int j = i + 1; j < N; ++j) {
      if (dist(rng) < p_edge) {
        neighbors[i].insert(j);
        neighbors[j].insert(i);
      }
    }
  }

  // Health States: 0=S, 1=I, 2=R
  std::vector<int8_t> state(N, 0);
  std::vector<int> idx(N);
  std::iota(idx.begin(), idx.end(), 0);
  std::shuffle(idx.begin(), idx.end(), rng);
  for (int i = 0; i < n_infected0; ++i)
    state[idx[i]] = 1;

  SimulationResult res;
  res.infected_fraction.resize(T + 1);
  res.rewire_counts.assign(T + 1, 0);

  // Main Simulation Loop
  for (int t = 0; t <= T; ++t) {
    // Record current state
    int current_i = 0;
    for (int s : state)
      if (s == 1)
        current_i++;
    res.infected_fraction[t] = (double)current_i / N;

    if (t == T)
      break;

    // 1. Infection Phase
    std::vector<int> to_infect;
    for (int i = 0; i < N; ++i) {
      if (state[i] == 1) {
        for (int nb : neighbors[i]) {
          if (state[nb] == 0 && dist(rng) < beta)
            to_infect.push_back(nb);
        }
      }
    }
    for (int n : to_infect)
      state[n] = 1;

    // 2. Recovery Phase
    for (int i = 0; i < N; ++i) {
      if (state[i] == 1 && dist(rng) < gamma)
        state[i] = 2;
    }

    // 3. Rewiring Phase
    long long rewires = 0;
    std::vector<std::pair<int, int>> si_edges;
    for (int i = 0; i < N; ++i) {
      if (state[i] == 0) {
        for (int nb : neighbors[i]) {
          if (state[nb] == 1)
            si_edges.push_back({i, nb});
        }
      }
    }

    for (auto &edge : si_edges) {
      if (dist(rng) < rho) {
        int s = edge.first;
        int i_node = edge.second;
        if (neighbors[s].find(i_node) == neighbors[s].end())
          continue;

        neighbors[s].erase(i_node);
        neighbors[i_node].erase(s);

        // Rejection sampling for new partner
        for (int attempts = 0; attempts < 50; ++attempts) {
          int cand = node_dist(rng);
          if (cand != s && neighbors[s].find(cand) == neighbors[s].end()) {
            neighbors[s].insert(cand);
            neighbors[cand].insert(s);
            rewires++;
            break;
          }
        }
      }
    }
    res.rewire_counts[t + 1] = rewires;
  }

  // Degree Histogram
  res.degree_histogram.assign(31, 0);
  for (int i = 0; i < N; ++i) {
    int d = std::min((int)neighbors[i].size(), 30);
    res.degree_histogram[d]++;
  }

  return res;
}
