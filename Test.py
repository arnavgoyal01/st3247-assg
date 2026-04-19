import simulation_wrapper
import pandas as pd
import numpy as np

def createTestData(beta = 0.3, gamma = 0.1, rho = 0.2):
    params = {
        "beta": beta,        # Infection rate
        "gamma": gamma,       # Recovery rate
        "rho": rho,         # Rewiring rate
        "N": 200,          # Population size
        "p_edge": 0.05,     # Edge probability
        "n_infected0": 5,  # Initial infected
        "T": 200,            # Time steps
        "repl" : 100000
    }

    sr = simulation_wrapper.run_simulation(**params)
    inf = pd.Series(index = list(range(len(sr["infected_fraction"]))), data = sr["infected_fraction"])
    rc = pd.Series(index = list(range(len(sr["rewire_counts"]))), data = sr["rewire_counts"])
    ds = pd.Series(index = list(range(len(sr["degree_histogram"]))), data = sr["degree_histogram"])

    return inf, rc, ds




if __name__ == "__main__":
    tup = createTestData()
    tup[0].to_csv("test_data/infection.csv")
    tup[1].to_csv("test_data/rewire_counts.csv")
    tup[2].to_csv("test_data/degree_histogram.csv")
