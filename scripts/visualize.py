#!/usr/bin/env python3
"""
plotting script for the MC simulations
run this after running the C++ programs

requires: matplotlib, pandas, numpy
(pip install matplotlib pandas numpy)
"""

import pandas as pd
import matplotlib.pyplot as plt
import numpy as np
import os
import sys

# tried a bunch of styles, this one looks decent
# plt.style.use('ggplot')  # too colorful
# plt.style.use('seaborn')  # deprecated apparently
try:
    plt.style.use('seaborn-v0_8-whitegrid')
except:
    plt.style.use('seaborn-whitegrid')  # older matplotlib


def plot_pi():
    """pi estimation convergence plot"""

    if not os.path.exists('data/pi_convergence.csv'):
        print("pi_convergence.csv not found - run pi_estimation first")
        return False

    df = pd.read_csv('data/pi_convergence.csv')

    fig, (ax1, ax2) = plt.subplots(1, 2, figsize=(12, 5))

    # left: estimate vs N
    ax1.axhline(y=np.pi, color='r', ls='--', lw=1.5, label=r'True $\pi$')
    ax1.plot(df['samples'], df['pi_estimate'], 'b-', alpha=0.7, lw=0.8, label='MC estimate')
    ax1.set_xlabel('Number of samples')
    ax1.set_ylabel(r'Estimated $\pi$')
    ax1.set_title(r'Monte Carlo $\pi$ Estimation')
    ax1.set_xscale('log')
    ax1.legend()
    ax1.set_ylim([3.0, 3.3])

    # right: error convergence (log-log)
    ax2.loglog(df['samples'], df['error'], 'b.', ms=1, alpha=0.5, label='Actual error')
    ax2.loglog(df['samples'], df['error_theoretical'], 'r-', lw=2,
               label=r'$\propto 1/\sqrt{N}$')
    ax2.set_xlabel('N')
    ax2.set_ylabel('Error')
    ax2.set_title('Error Convergence')
    ax2.legend()

    plt.tight_layout()
    plt.savefig('data/pi_convergence.png', dpi=150)
    print("saved: data/pi_convergence.png")
    plt.close()
    return True


def plot_muon():
    """muon decay plots - 2x2 figure"""

    if not os.path.exists('data/muon_decay_histogram.csv'):
        print("muon data not found - run muon_decay first")
        return False

    hist = pd.read_csv('data/muon_decay_histogram.csv')
    surv = pd.read_csv('data/muon_survival_curve.csv')

    fig, axes = plt.subplots(2, 2, figsize=(12, 10))

    # histogram
    ax = axes[0,0]
    w = hist['time_us'].iloc[1] - hist['time_us'].iloc[0]
    ax.bar(hist['time_us'], hist['count'], width=w*0.9, alpha=0.7, color='steelblue', label='Simulated')
    ax.plot(hist['time_us'], hist['theoretical_count'], 'r-', lw=2, label='Theory')
    ax.set_xlabel(r'Decay time ($\mu$s)')
    ax.set_ylabel('Count')
    ax.set_title('Decay Time Distribution')
    ax.legend()

    # survival curve (semilog)
    ax = axes[0,1]
    ax.semilogy(surv['time_us'], surv['n_surviving'], 'b.', ms=2, alpha=0.6, label='Simulated')
    ax.semilogy(surv['time_us'], surv['n_theoretical'], 'r-', lw=2, label=r'$N_0 e^{-t/\tau}$')
    ax.set_xlabel(r't ($\mu$s)')
    ax.set_ylabel('N surviving')
    ax.set_title('Survival Curve')
    ax.legend()
    ax.set_ylim([1e3, 1.5e6])

    # survival fraction
    ax = axes[1,0]
    ax.plot(hist['time_us'], hist['survival_fraction'], 'bo', ms=3, alpha=0.6, label='Sim')
    ax.plot(hist['time_us'], hist['theoretical_survival'], 'r-', lw=2, label='Theory')
    ax.axhline(y=0.5, color='gray', ls=':', alpha=0.7)
    ax.axvline(x=2.2*np.log(2), color='gray', ls=':', alpha=0.7)
    ax.annotate(r'$t_{1/2}$', xy=(2.2*np.log(2), 0.5), xytext=(2.5, 0.55), fontsize=10)
    ax.set_xlabel(r't ($\mu$s)')
    ax.set_ylabel('Survival fraction')
    ax.set_title('Fraction Remaining')
    ax.legend()

    # residuals
    ax = axes[1,1]
    # normalized residuals: (O-E)/sqrt(E)
    # should be ~N(0,1) if model is correct
    resid = (hist['count'] - hist['theoretical_count']) / np.sqrt(hist['theoretical_count'])
    ax.bar(hist['time_us'], resid, width=w*0.9, alpha=0.7, color='steelblue')
    ax.axhline(y=0, color='r', lw=1)
    ax.axhline(y=2, color='r', ls='--', lw=0.8, alpha=0.5)
    ax.axhline(y=-2, color='r', ls='--', lw=0.8, alpha=0.5)
    ax.set_xlabel(r'Decay time ($\mu$s)')
    ax.set_ylabel(r'Residual ($\sigma$)')
    ax.set_title(r'Normalized Residuals')
    ax.set_ylim([-5, 5])

    plt.tight_layout()
    plt.savefig('data/muon_decay_analysis.png', dpi=150)
    print("saved: data/muon_decay_analysis.png")
    plt.close()
    return True


if __name__ == '__main__':
    # cd to project root if needed
    if os.path.basename(os.getcwd()) == 'scripts':
        os.chdir('..')

    print("generating plots...")
    print()

    ok = True
    if not plot_pi():
        ok = False
    if not plot_muon():
        ok = False

    if ok:
        print("\ndone!")
    else:
        print("\nsome plots failed - run the simulations first")
        sys.exit(1)
