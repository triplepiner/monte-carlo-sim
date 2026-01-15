/*
 * Monte Carlo Muon Decay Simulation
 *
 * Simulates the radioactive decay of muons using Monte Carlo methods.
 * Muons are fundamental particles (heavy electrons, basically) with a mean
 * lifetime of about 2.2 microseconds. They're produced in cosmic ray showers
 * and are super important in particle physics experiments.
 *
 * Physics background:
 * - Muon mean lifetime: tau = 2.197 us (we use 2.2 us)
 * - Decay constant: lambda = 1/tau
 * - Half-life: t_1/2 = tau * ln(2) ~ 1.52 us
 * - Survival probability: N(t) = N0 * exp(-t/tau)
 *
 * The exponential distribution naturally models radioactive decay because
 * decay is a memoryless process - the probability of decay doesn't depend
 * on how long the particle has existed.
 *
 * This kind of simulation is used in GEANT4 for modeling detector responses
 * and in Pythia for hadron decay chains.
 *
 * Author: Makar
 * For: CERN application portfolio
 */

#include <iostream>
#include <fstream>
#include <random>
#include <cmath>
#include <vector>
#include <iomanip>
#include <algorithm>
#include <numeric>

// Physical constants
constexpr double MUON_LIFETIME = 2.2;     // Mean lifetime in microseconds
constexpr double DECAY_CONSTANT = 1.0 / MUON_LIFETIME;  // lambda = 1/tau

int main() {
    // Simulation parameters
    constexpr int N_MUONS = 1'000'000;    // Number of muons to simulate
    constexpr double T_MAX = 15.0;         // Maximum time to consider (us)
    constexpr int N_BINS = 100;            // Number of histogram bins
    constexpr double BIN_WIDTH = T_MAX / N_BINS;

    // Set up RNG
    std::random_device rd;
    std::mt19937_64 gen(rd());

    // Exponential distribution with rate parameter lambda
    // This gives us decay times distributed as P(t) = lambda * exp(-lambda * t)
    std::exponential_distribution<double> decay_dist(DECAY_CONSTANT);

    // Histogram to bin decay times
    std::vector<int> histogram(N_BINS, 0);

    // Store some individual decay times for the detailed output
    std::vector<double> decay_times;
    decay_times.reserve(N_MUONS);

    std::cout << "Muon Decay Monte Carlo Simulation\n";
    std::cout << "==================================\n";
    std::cout << "Muon lifetime (tau): " << MUON_LIFETIME << " us\n";
    std::cout << "Decay constant (lambda): " << DECAY_CONSTANT << " /us\n";
    std::cout << "Half-life: " << MUON_LIFETIME * std::log(2) << " us\n";
    std::cout << "Simulating " << N_MUONS << " muons...\n\n";

    // Generate decay times for all muons
    for (int i = 0; i < N_MUONS; ++i) {
        double t = decay_dist(gen);
        decay_times.push_back(t);

        // Bin the decay time
        if (t < T_MAX) {
            int bin = static_cast<int>(t / BIN_WIDTH);
            if (bin < N_BINS) {
                histogram[bin]++;
            }
        }
    }

    // Calculate statistics
    double mean_decay_time = std::accumulate(decay_times.begin(), decay_times.end(), 0.0) / N_MUONS;

    double variance = 0.0;
    for (double t : decay_times) {
        variance += (t - mean_decay_time) * (t - mean_decay_time);
    }
    variance /= (N_MUONS - 1);
    double std_dev = std::sqrt(variance);

    // Sort for median calculation
    std::vector<double> sorted_times = decay_times;
    std::sort(sorted_times.begin(), sorted_times.end());
    double median = sorted_times[N_MUONS / 2];

    std::cout << "Statistics from simulation:\n";
    std::cout << "  Mean decay time:   " << std::setprecision(4) << mean_decay_time << " us ";
    std::cout << "(theory: " << MUON_LIFETIME << " us)\n";
    std::cout << "  Std deviation:     " << std_dev << " us ";
    std::cout << "(theory: " << MUON_LIFETIME << " us)\n";
    std::cout << "  Median decay time: " << median << " us ";
    std::cout << "(theory: " << MUON_LIFETIME * std::log(2) << " us)\n";

    // Write histogram data to CSV
    std::ofstream hist_file("data/muon_decay_histogram.csv");
    if (!hist_file.is_open()) {
        std::cerr << "Error: Could not open histogram output file.\n";
        return 1;
    }

    hist_file << "time_us,count,theoretical_count,survival_fraction,theoretical_survival\n";

    // The theoretical count in each bin:
    // We expect N0 * (exp(-t1/tau) - exp(-t2/tau)) muons to decay in [t1, t2]
    // which equals N0 * exp(-t1/tau) * (1 - exp(-bin_width/tau))

    for (int i = 0; i < N_BINS; ++i) {
        double t_center = (i + 0.5) * BIN_WIDTH;
        double t_low = i * BIN_WIDTH;

        // Theoretical number of decays in this bin
        double theoretical = N_MUONS * std::exp(-t_low / MUON_LIFETIME)
                           * (1 - std::exp(-BIN_WIDTH / MUON_LIFETIME));

        // Cumulative survival: fraction of muons that haven't decayed by time t
        // Count how many muons lived longer than t_center
        int surviving = 0;
        for (double t : decay_times) {
            if (t > t_center) surviving++;
        }
        double survival_fraction = static_cast<double>(surviving) / N_MUONS;
        double theoretical_survival = std::exp(-t_center / MUON_LIFETIME);

        hist_file << std::setprecision(6)
                  << t_center << ","
                  << histogram[i] << ","
                  << theoretical << ","
                  << survival_fraction << ","
                  << theoretical_survival << "\n";
    }

    hist_file.close();

    // Write survival curve data (N(t) vs t)
    std::ofstream survival_file("data/muon_survival_curve.csv");
    if (!survival_file.is_open()) {
        std::cerr << "Error: Could not open survival curve output file.\n";
        return 1;
    }

    survival_file << "time_us,n_surviving,n_theoretical,ratio\n";

    // Sample the survival curve at regular intervals
    constexpr int N_POINTS = 200;
    constexpr double DT = T_MAX / N_POINTS;

    for (int i = 0; i <= N_POINTS; ++i) {
        double t = i * DT;

        // Count muons still "alive" at time t
        int n_surviving = 0;
        for (double decay_t : decay_times) {
            if (decay_t > t) n_surviving++;
        }

        double n_theoretical = N_MUONS * std::exp(-t / MUON_LIFETIME);

        survival_file << std::setprecision(6)
                      << t << ","
                      << n_surviving << ","
                      << n_theoretical << ","
                      << (n_theoretical > 0 ? n_surviving / n_theoretical : 0) << "\n";
    }

    survival_file.close();

    // Chi-squared test for goodness of fit
    double chi_squared = 0.0;
    int dof = 0;  // degrees of freedom

    for (int i = 0; i < N_BINS; ++i) {
        double t_low = i * BIN_WIDTH;
        double expected = N_MUONS * std::exp(-t_low / MUON_LIFETIME)
                        * (1 - std::exp(-BIN_WIDTH / MUON_LIFETIME));

        // Only include bins with sufficient expected counts (standard practice)
        if (expected >= 5) {
            chi_squared += std::pow(histogram[i] - expected, 2) / expected;
            dof++;
        }
    }

    dof -= 1;  // Subtract 1 for the normalization constraint

    std::cout << "\nGoodness of fit:\n";
    std::cout << "  Chi-squared: " << std::setprecision(2) << chi_squared << "\n";
    std::cout << "  Degrees of freedom: " << dof << "\n";
    std::cout << "  Chi-squared/dof: " << chi_squared / dof << "\n";
    std::cout << "  (should be close to 1.0 for a good fit)\n";

    std::cout << "\nOutput files written:\n";
    std::cout << "  data/muon_decay_histogram.csv\n";
    std::cout << "  data/muon_survival_curve.csv\n";

    return 0;
}
