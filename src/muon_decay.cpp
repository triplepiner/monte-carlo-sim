/*
 * Muon Decay Monte Carlo
 *
 * Simulates radioactive decay using exponential distribution.
 * muon lifetime τ = 2.197 μs (PDG 2024), using 2.2 for simplicity
 *
 * the exponential distribution is "memoryless" - P(decay) doesnt depend
 * on how long the particle has already existed. this is the key insight
 * for why exp dist is the right choice here
 *
 * same approach used in GEANT4 / Pythia for particle decays
 */

#include <iostream>
#include <fstream>
#include <random>
#include <cmath>
#include <vector>
#include <iomanip>
#include <algorithm>
#include <numeric>

// PDG value is 2.1969811 ± 0.0000022 μs
// using 2.2 because easier to remember lol
const double TAU = 2.2;         // mean lifetime [μs]
const double LAMBDA = 1.0/TAU;  // decay rate

int main() {
    // sim params
    const int N = 1000000;       // number of muons (1M is plenty)
    const double t_max = 15.0;   // [μs] ~7 lifetimes, covers 99.9% of decays
    const int nbins = 100;
    const double dt = t_max / nbins;

    // RNG
    std::random_device rd;
    std::mt19937_64 rng(rd());
    std::exponential_distribution<> exp_dist(LAMBDA);

    std::vector<int> hist(nbins, 0);        // decay time histogram
    std::vector<double> times;              // individual decay times
    times.reserve(N);

    std::cout << "=== Muon Decay Simulation ===" << std::endl;
    std::cout << "tau = " << TAU << " μs" << std::endl;
    std::cout << "lambda = " << LAMBDA << " /μs" << std::endl;
    std::cout << "t_1/2 = " << TAU * log(2) << " μs" << std::endl;
    std::cout << "N = " << N << std::endl;
    std::cout << std::endl;

    // generate all decay times
    for (int i = 0; i < N; i++) {
        double t = exp_dist(rng);
        times.push_back(t);

        // bin it
        if (t < t_max) {
            int bin = (int)(t / dt);
            if (bin < nbins) hist[bin]++;
        }
    }

    // === compute statistics ===

    // mean
    double sum = 0;
    for (int i = 0; i < N; i++) sum += times[i];
    double mean = sum / N;

    // variance (using N-1 for unbiased estimator)
    double var = 0;
    for (int i = 0; i < N; i++) {
        double diff = times[i] - mean;
        var += diff * diff;
    }
    var /= (N - 1);
    double sigma = sqrt(var);

    // median - need to sort first
    // (making a copy bc dont want to mess up original order)
    std::vector<double> sorted = times;
    std::sort(sorted.begin(), sorted.end());
    double median = sorted[N/2];  // close enough for large N

    std::cout << "results:" << std::endl;
    std::cout << "  mean   = " << std::fixed << std::setprecision(4) << mean;
    std::cout << " μs (theory: " << TAU << ")" << std::endl;
    std::cout << "  stddev = " << sigma;
    std::cout << " μs (theory: " << TAU << ")" << std::endl;  // exp dist has σ=μ
    std::cout << "  median = " << median;
    std::cout << " μs (theory: " << TAU*log(2) << ")" << std::endl;

    // === write histogram data ===

    std::ofstream f1("data/muon_decay_histogram.csv");
    if (!f1) {
        std::cerr << "cant open histogram file" << std::endl;
        return 1;
    }

    f1 << "time_us,count,theoretical_count,survival_fraction,theoretical_survival" << std::endl;

    for (int i = 0; i < nbins; i++) {
        double t_mid = (i + 0.5) * dt;
        double t_lo = i * dt;

        // expected counts in bin: N * P(t_lo < T < t_hi)
        // = N * [exp(-t_lo/tau) - exp(-t_hi/tau)]
        // = N * exp(-t_lo/tau) * [1 - exp(-dt/tau)]
        double expected = N * exp(-t_lo/TAU) * (1 - exp(-dt/TAU));

        // survival fraction at t_mid
        int alive = 0;
        for (int j = 0; j < N; j++) {
            if (times[j] > t_mid) alive++;
        }
        double surv = (double)alive / N;
        double surv_theory = exp(-t_mid / TAU);

        f1 << t_mid << "," << hist[i] << "," << expected << ",";
        f1 << surv << "," << surv_theory << std::endl;
    }
    f1.close();

    // === survival curve N(t) ===
    // this is a bit slow but whatever, its O(N*npoints)

    std::ofstream f2("data/muon_survival_curve.csv");
    if (!f2) {
        std::cerr << "cant open survival file" << std::endl;
        return 1;
    }

    f2 << "time_us,n_surviving,n_theoretical,ratio" << std::endl;

    int npts = 200;
    for (int i = 0; i <= npts; i++) {
        double t = i * t_max / npts;

        int surv = 0;
        for (int j = 0; j < N; j++) {
            if (times[j] > t) surv++;
        }

        double n_theory = N * exp(-t/TAU);

        f2 << t << "," << surv << "," << n_theory << ",";
        f2 << (n_theory > 0 ? surv/n_theory : 0) << std::endl;
    }
    f2.close();

    // === chi-squared test ===
    // see: https://en.wikipedia.org/wiki/Pearson%27s_chi-squared_test

    double chi2 = 0;
    int ndof = 0;
    for (int i = 0; i < nbins; i++) {
        double t_lo = i * dt;
        double expected = N * exp(-t_lo/TAU) * (1 - exp(-dt/TAU));

        // skip bins with low expected counts (standard practice)
        // otherwise chi2 can blow up
        if (expected < 5) continue;

        double diff = hist[i] - expected;
        chi2 += (diff * diff) / expected;
        ndof++;
    }
    ndof--;  // lose 1 dof for normalization

    std::cout << std::endl;
    std::cout << "chi-squared test:" << std::endl;
    std::cout << "  chi2 = " << std::setprecision(1) << chi2 << std::endl;
    std::cout << "  dof  = " << ndof << std::endl;
    std::cout << "  chi2/dof = " << chi2/ndof << " (want ~1)" << std::endl;

    std::cout << std::endl;
    std::cout << "output:" << std::endl;
    std::cout << "  data/muon_decay_histogram.csv" << std::endl;
    std::cout << "  data/muon_survival_curve.csv" << std::endl;

    // TODO: this is O(N^2) for survival curve, could sort times first
    //       and use binary search but its fast enough for now

    return 0;
}
