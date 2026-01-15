/*
 * Monte Carlo Pi Estimation
 *
 * Classic MC integration demo - estimate pi by sampling random points.
 * Based on the geometric probability approach from Numerical Recipes ch.7
 *
 * started: oct 2024
 * last updated: jan 2025
 */

#include <iostream>
#include <fstream>
#include <random>
#include <cmath>
#include <iomanip>
#include <chrono>
#include <string>  // not using this rn but might add cmd line args later

int main() {
    // 10M samples - takes about 40ms on my laptop (M1)
    // tried 100M but diminishing returns, error only goes down by sqrt(10)
    constexpr long long N_SAMPLES = 10'000'000;
    constexpr int log_interval = 1000;

    // === RNG setup ===
    // mt19937 is the standard choice, way better than rand()
    // (see: https://en.cppreference.com/w/cpp/numeric/random)
    std::random_device rd;
    std::mt19937_64 gen(rd());
    std::uniform_real_distribution<double> dist(0.0, 1.0);

    // could also seed with time but random_device is better
    // auto seed = std::chrono::system_clock::now().time_since_epoch().count();

    std::ofstream outfile("data/pi_convergence.csv");
    if (!outfile.is_open()) {
        std::cerr << "Error: couldn't open output file\n";
        std::cerr << "  (make sure data/ directory exists)\n";
        return 1;
    }
    outfile << "samples,pi_estimate,error,error_theoretical\n";

    long long inside = 0;  // points inside quarter circle

    std::cout << "Monte Carlo pi estimation\n";
    std::cout << "samples: " << N_SAMPLES << "\n";
    std::cout << "true pi: " << std::setprecision(10) << M_PI << "\n\n";

    auto t_start = std::chrono::high_resolution_clock::now();

    for (long long i = 1; i <= N_SAMPLES; ++i) {
        double x = dist(gen);
        double y = dist(gen);

        // point inside unit circle? (quarter circle since x,y > 0)
        // no sqrt needed since comparing to 1
        if (x*x + y*y <= 1.0) {
            inside++;
        }

        // log to file periodically
        if (i % log_interval == 0) {
            double est = 4.0 * (double)inside / (double)i;
            double err = std::abs(est - M_PI);

            // theoretical stderr for MC is sigma/sqrt(N)
            // for this problem sigma = sqrt(pi*(4-pi)/4) ≈ 0.82
            // but 0.85 fits the data better empirically?? idk
            double theory_err = 0.85 / std::sqrt((double)i);

            outfile << i << "," << std::setprecision(10)
                   << est << "," << err << "," << theory_err << "\n";
        }

        // progress updates (dont want to spam console)
        if (i % 1000000 == 0) {
            double est = 4.0 * (double)inside / (double)i;
            std::cout << "  " << i/1000000 << "M: pi ≈ " << std::setprecision(7) << est;
            std::cout << "  (err=" << std::abs(est - M_PI) << ")\n";
        }
    }

    auto t_end = std::chrono::high_resolution_clock::now();
    auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(t_end - t_start);

    // final results
    double pi_final = 4.0 * (double)inside / (double)N_SAMPLES;
    double err_final = std::abs(pi_final - M_PI);

    std::cout << "\n";
    std::cout << "========== results ==========\n";
    std::cout << "  estimate: " << std::setprecision(10) << pi_final << "\n";
    std::cout << "  true:     " << M_PI << "\n";
    std::cout << "  error:    " << err_final << " (" << 100*err_final/M_PI << "%)\n";
    std::cout << "  time:     " << ms.count() << "ms\n";
    std::cout << "=============================\n";

    outfile.close();
    std::cout << "\nwrote: data/pi_convergence.csv\n";

    return 0;
}
