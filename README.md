# Monte Carlo Physics Simulations

Monte Carlo simulations for estimating π and modeling muon decay. Built to demonstrate understanding of statistical methods used in particle physics.

## Background

Monte Carlo methods are at the heart of modern particle physics. When you can't solve an integral analytically (which is most of the time in HEP), you throw random numbers at it. The name comes from the Monte Carlo Casino—Stanislaw Ulam came up with the idea while playing solitaire and wondering about the odds of winning.

### Why Monte Carlo?

Traditional numerical integration (like Simpson's rule) scales terribly with dimension. For a d-dimensional integral with n points per dimension, you need n^d evaluations. Monte Carlo doesn't care about dimension—convergence always goes as 1/√N regardless of how many dimensions you're integrating over. This is huge for particle physics where we're often integrating over 10+ dimensional phase spaces.

The tradeoff is that MC convergence is slow (you need 100x more samples to get 10x better precision), but for high-dimensional problems it's still way faster than any deterministic method.

### Applications in Particle Physics

**GEANT4** - The standard toolkit for simulating particle interactions with matter. Used by basically every HEP experiment (ATLAS, CMS, LHCb, etc.) to model how particles travel through detectors. It uses MC for sampling interaction probabilities, secondary particle production, and energy deposition.

**Pythia** - Event generator for high-energy collisions. When protons collide at the LHC, Pythia simulates the full parton shower, hadronization, and decay chains using MC methods. Understanding what "typical" collision events look like is crucial for finding rare new physics.

**MadGraph** - Calculates matrix elements for arbitrary processes and generates events. The phase space integration is done with MC.

**FLUKA, MCNP** - Used for radiation transport, shielding calculations, dosimetry.

## Project Structure

```
.
├── src/
│   ├── pi_estimation.cpp      # Monte Carlo π estimation
│   └── muon_decay.cpp         # Muon decay simulation
├── scripts/
│   └── visualize.py           # Plotting script
├── data/                      # Output CSV files and plots
├── Makefile
└── README.md
```

## Building and Running

Requirements:
- C++17 compatible compiler (g++ or clang++)
- Python 3 with matplotlib, pandas, numpy

```bash
# Build both simulations
make

# Build and run
make run

# Run simulations and generate plots
make plots

# Clean up
make clean
```

## Simulations

### 1. Pi Estimation

The classic MC demonstration. Drop random points in a unit square and count how many land inside a quarter circle. The ratio approximates π/4 since:

```
Area of quarter circle / Area of square = (π r²/4) / r² = π/4
```

The simulation tracks convergence over 10 million samples and outputs data showing how the estimate improves. Error decreases as 1/√N, which you can see clearly in the log-log plot.

**Output:** `data/pi_convergence.csv` with columns: samples, pi_estimate, error, error_theoretical

### 2. Muon Decay

Muons (μ⁻) are fundamental particles—basically heavy electrons. They're unstable and decay via the weak force:

```
μ⁻ → e⁻ + ν̄ₑ + νᵤ
```

The mean lifetime is τ = 2.197 μs (we use 2.2 μs). Radioactive decay follows exponential statistics:

```
N(t) = N₀ exp(-t/τ)
```

This simulation generates decay times from an exponential distribution (which naturally models memoryless decay processes) and compares the results with theoretical predictions. We also compute a chi-squared goodness-of-fit test.

Why muons matter for CERN:
- Muon detection is crucial for many physics signatures (Higgs → 4μ was one of the discovery channels)
- Understanding muon timing and lifetimes is important for detector design
- Cosmic ray muons are used for detector calibration

**Output:**
- `data/muon_decay_histogram.csv` - Binned decay times with theoretical comparison
- `data/muon_survival_curve.csv` - N(t) vs t with theoretical prediction

## Results

After running `make plots`, you'll get:

**pi_convergence.png** - Shows the estimate approaching π and the 1/√N error scaling

**muon_decay_analysis.png** - Four-panel figure with:
- Decay time histogram vs theory
- Semi-log survival curve
- Survival fraction over time
- Normalized residuals (should be Gaussian with σ≈1 for a good fit)

## Technical Notes

### Random Number Generation

Both simulations use the Mersenne Twister (`std::mt19937_64`) seeded from `std::random_device`. MT has a period of 2^19937-1, which is way more than enough for these simulations. For production HEP code, you'd want to be more careful about RNG quality and reproducibility (CLHEP has dedicated generators for this).

### Convergence

For the pi estimation, theoretical error is σ/√N where σ² = π(4-π)/4 ≈ 0.66, giving σ ≈ 0.81.

For exponential decay, the sample mean converges to τ and sample variance converges to τ² (both properties of the exponential distribution).

### Performance

With -O3 optimization, the pi estimation runs ~10M samples in about 200ms on a modern CPU. The muon decay simulation takes a bit longer due to histogram bookkeeping.

## References

- Numerical Recipes, Ch. 7 - Good practical intro to MC methods
- PDG Review on Monte Carlo Techniques - [pdg.lbl.gov](https://pdg.lbl.gov)
- GEANT4 Physics Reference Manual - Detailed documentation of all the MC physics
- Pythia 8 documentation - [pythia.org](https://pythia.org)

## License

MIT
