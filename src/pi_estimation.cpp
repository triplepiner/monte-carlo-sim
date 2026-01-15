/*
 * Monte Carlo Pi Estimation
 *
 * Classic demonstration of Monte Carlo integration - estimating pi by
 * randomly sampling points in a unit square and counting how many fall
 * inside a quarter circle.
 *
 * The ratio of points inside the circle to total points approximates pi/4,
 * since the area of a quarter circle with r=1 is pi/4, and the unit square
 * has area 1.
 *
 * Convergence goes as 1/sqrt(N) - a fundamental property of Monte Carlo methods.
 * This is actually why MC is so powerful for high-dimensional integrals: the
 * convergence rate doesn't depend on dimensionality.
 *
 * Author: Makar
 * For: CERN application portfolio
 */

#include <iostream>
#include <fstream>
#include <random>
#include <cmath>
#include <iomanip>
#include <chrono>

int main() {
    // Total number of random samples
    // 10 million gives us good convergence data
    constexpr long long N_SAMPLES = 10'000'000;

    // How often to record the current estimate
    // We want enough data points for a nice plot but not a huge file
    constexpr int LOG_INTERVAL = 1000;

    // Set up the Mersenne Twister PRNG
    // Using random_device for seeding - this pulls from /dev/urandom on Linux
    // or equivalent on other systems
    std::random_device rd;
    std::mt19937_64 gen(rd());
    std::uniform_real_distribution<double> dist(0.0, 1.0);

    // Open output file for convergence data
    std::ofstream outfile("data/pi_convergence.csv");
    if (!outfile.is_open()) {
        std::cerr << "Error: Could not open output file. Make sure data/ directory exists.\n";
        return 1;
    }

    // CSV header
    outfile << "samples,pi_estimate,error,error_theoretical\n";

    long long inside_circle = 0;

    std::cout << "Starting Monte Carlo pi estimation with " << N_SAMPLES << " samples...\n";
    std::cout << "True value of pi: " << std::setprecision(10) << M_PI << "\n\n";

    auto start_time = std::chrono::high_resolution_clock::now();

    for (long long i = 1; i <= N_SAMPLES; ++i) {
        // Generate random point in unit square [0,1] x [0,1]
        double x = dist(gen);
        double y = dist(gen);

        // Check if point falls inside quarter circle of radius 1
        // Using x^2 + y^2 <= 1 (no need for sqrt since we compare to 1)
        if (x*x + y*y <= 1.0) {
            ++inside_circle;
        }

        // Log progress at intervals
        if (i % LOG_INTERVAL == 0) {
            double pi_estimate = 4.0 * static_cast<double>(inside_circle) / static_cast<double>(i);
            double error = std::abs(pi_estimate - M_PI);

            // Theoretical error for Monte Carlo: sigma/sqrt(N)
            // For this problem, variance is pi(4-pi)/4, so sigma ~ 0.85
            double theoretical_error = 0.85 / std::sqrt(static_cast<double>(i));

            outfile << i << ","
                    << std::setprecision(10) << pi_estimate << ","
                    << error << ","
                    << theoretical_error << "\n";
        }

        // Print occasional updates to console
        if (i % 1'000'000 == 0) {
            double pi_estimate = 4.0 * static_cast<double>(inside_circle) / static_cast<double>(i);
            std::cout << "Progress: " << i/1'000'000 << "M samples, "
                      << "pi ~ " << std::setprecision(8) << pi_estimate
                      << " (error: " << std::abs(pi_estimate - M_PI) << ")\n";
        }
    }

    auto end_time = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end_time - start_time);

    // Final result
    double final_estimate = 4.0 * static_cast<double>(inside_circle) / static_cast<double>(N_SAMPLES);
    double final_error = std::abs(final_estimate - M_PI);

    std::cout << "\n========== RESULTS ==========\n";
    std::cout << "Final pi estimate: " << std::setprecision(10) << final_estimate << "\n";
    std::cout << "True value:        " << M_PI << "\n";
    std::cout << "Absolute error:    " << final_error << "\n";
    std::cout << "Relative error:    " << (final_error / M_PI) * 100 << "%\n";
    std::cout << "Execution time:    " << duration.count() << " ms\n";
    std::cout << "=============================\n";

    outfile.close();
    std::cout << "\nConvergence data written to data/pi_convergence.csv\n";

    return 0;
}
