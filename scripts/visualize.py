#!/usr/bin/env python3
"""
Visualization script for Monte Carlo simulations.
Generates publication-quality plots for pi estimation convergence
and muon decay simulation results.

Author: Makar
"""

import pandas as pd
import matplotlib.pyplot as plt
import numpy as np
import os
import sys

# Use a clean style
plt.style.use('seaborn-v0_8-whitegrid')

def plot_pi_convergence():
    """Plot the convergence of pi estimation with sample size."""

    filepath = 'data/pi_convergence.csv'
    if not os.path.exists(filepath):
        print(f"Warning: {filepath} not found. Run pi_estimation first.")
        return False

    df = pd.read_csv(filepath)

    fig, axes = plt.subplots(1, 2, figsize=(12, 5))

    # Left plot: Pi estimate vs samples
    ax1 = axes[0]
    ax1.axhline(y=np.pi, color='red', linestyle='--', linewidth=1.5, label=r'True $\pi$')
    ax1.plot(df['samples'], df['pi_estimate'], 'b-', alpha=0.7, linewidth=0.8, label='MC estimate')
    ax1.set_xlabel('Number of samples')
    ax1.set_ylabel(r'Estimated $\pi$')
    ax1.set_title(r'Monte Carlo $\pi$ Estimation')
    ax1.set_xscale('log')
    ax1.legend(loc='upper right')
    ax1.set_ylim([3.0, 3.3])

    # Right plot: Error convergence (log-log)
    ax2 = axes[1]
    ax2.loglog(df['samples'], df['error'], 'b.', markersize=1, alpha=0.5, label='Actual error')
    ax2.loglog(df['samples'], df['error_theoretical'], 'r-', linewidth=2,
               label=r'Theoretical $\propto 1/\sqrt{N}$')
    ax2.set_xlabel('Number of samples')
    ax2.set_ylabel('Absolute error')
    ax2.set_title('Error Convergence')
    ax2.legend(loc='upper right')

    plt.tight_layout()
    plt.savefig('data/pi_convergence.png', dpi=150, bbox_inches='tight')
    print("Saved: data/pi_convergence.png")
    plt.close()

    return True


def plot_muon_decay():
    """Plot muon decay simulation results."""

    hist_path = 'data/muon_decay_histogram.csv'
    survival_path = 'data/muon_survival_curve.csv'

    if not os.path.exists(hist_path) or not os.path.exists(survival_path):
        print("Warning: Muon decay data files not found. Run muon_decay first.")
        return False

    hist_df = pd.read_csv(hist_path)
    survival_df = pd.read_csv(survival_path)

    fig, axes = plt.subplots(2, 2, figsize=(12, 10))

    # Top left: Decay time histogram
    ax1 = axes[0, 0]
    width = hist_df['time_us'].iloc[1] - hist_df['time_us'].iloc[0]
    ax1.bar(hist_df['time_us'], hist_df['count'], width=width*0.9, alpha=0.7,
            label='Simulated', color='steelblue')
    ax1.plot(hist_df['time_us'], hist_df['theoretical_count'], 'r-', linewidth=2,
             label='Theoretical')
    ax1.set_xlabel(r'Decay time ($\mu$s)')
    ax1.set_ylabel('Count')
    ax1.set_title('Muon Decay Time Distribution')
    ax1.legend()

    # Top right: Survival curve (semi-log)
    ax2 = axes[0, 1]
    ax2.semilogy(survival_df['time_us'], survival_df['n_surviving'], 'b.',
                 markersize=2, alpha=0.6, label='Simulated')
    ax2.semilogy(survival_df['time_us'], survival_df['n_theoretical'], 'r-',
                 linewidth=2, label=r'$N_0 e^{-t/\tau}$')
    ax2.set_xlabel(r'Time ($\mu$s)')
    ax2.set_ylabel('Surviving muons')
    ax2.set_title('Survival Curve (Exponential Decay)')
    ax2.legend()
    ax2.set_ylim([1e3, 1.5e6])

    # Bottom left: Survival fraction comparison
    ax3 = axes[1, 0]
    ax3.plot(hist_df['time_us'], hist_df['survival_fraction'], 'bo',
             markersize=3, alpha=0.6, label='Simulated')
    ax3.plot(hist_df['time_us'], hist_df['theoretical_survival'], 'r-',
             linewidth=2, label='Theoretical')
    ax3.axhline(y=0.5, color='gray', linestyle=':', alpha=0.7)
    ax3.axvline(x=2.2*np.log(2), color='gray', linestyle=':', alpha=0.7)
    ax3.annotate(r'$t_{1/2}$', xy=(2.2*np.log(2), 0.5), xytext=(2.5, 0.55),
                fontsize=10)
    ax3.set_xlabel(r'Time ($\mu$s)')
    ax3.set_ylabel('Survival fraction')
    ax3.set_title('Fraction of Muons Remaining')
    ax3.legend()

    # Bottom right: Residuals (MC - theory)
    ax4 = axes[1, 1]
    # Calculate residuals for histogram
    residuals = (hist_df['count'] - hist_df['theoretical_count']) / np.sqrt(hist_df['theoretical_count'])
    ax4.bar(hist_df['time_us'], residuals, width=width*0.9, alpha=0.7, color='steelblue')
    ax4.axhline(y=0, color='red', linestyle='-', linewidth=1)
    ax4.axhline(y=2, color='red', linestyle='--', linewidth=0.8, alpha=0.5)
    ax4.axhline(y=-2, color='red', linestyle='--', linewidth=0.8, alpha=0.5)
    ax4.set_xlabel(r'Decay time ($\mu$s)')
    ax4.set_ylabel(r'Normalized residual ($\sigma$)')
    ax4.set_title(r'Residuals: (Observed - Expected) / $\sqrt{Expected}$')
    ax4.set_ylim([-5, 5])

    plt.tight_layout()
    plt.savefig('data/muon_decay_analysis.png', dpi=150, bbox_inches='tight')
    print("Saved: data/muon_decay_analysis.png")
    plt.close()

    return True


def main():
    print("Monte Carlo Simulation Visualization")
    print("=" * 40)

    # Change to project root if we're in scripts/
    if os.path.basename(os.getcwd()) == 'scripts':
        os.chdir('..')

    success = True

    print("\nGenerating pi convergence plot...")
    if not plot_pi_convergence():
        success = False

    print("\nGenerating muon decay plots...")
    if not plot_muon_decay():
        success = False

    if success:
        print("\nAll plots generated successfully!")
    else:
        print("\nSome plots could not be generated. Run the simulations first.")

    return 0 if success else 1


if __name__ == '__main__':
    sys.exit(main())
