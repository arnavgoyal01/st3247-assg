# distutils: language = c++

from libcpp.vector cimport vector
from libcpp.unordered_set cimport unordered_set

# Declare the C++ struct and function from the header
cdef extern from "SimulationResult.h":
    struct SimulationResult:
        vector[double] infected_fraction
        vector[long long] rewire_counts
        vector[long long] degree_histogram

    SimulationResult simulate(double beta, double gamma, double rho, int N,
                              double p_edge, int n_infected0, int T, int repl)

def run_simulation(double beta, double gamma, double rho, int N, 
                   double p_edge, int n_infected0, int T, int repl):
    """
    Python wrapper for the C++ simulate function.
    Returns a dictionary containing the simulation results.
    """
    # Call the C++ function
    cdef SimulationResult res = simulate(beta, gamma, rho, N, p_edge, n_infected0, T, repl)
    
    # Convert C++ vectors to Python lists and return as a dict
    return {
        "infected_fraction": res.infected_fraction,
        "rewire_counts": res.rewire_counts,
        "degree_histogram": res.degree_histogram
    }
