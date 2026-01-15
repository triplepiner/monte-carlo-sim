# Monte Carlo Simulations

Some Monte Carlo physics simulations I wrote to learn about statistical methods in particle physics. Includes pi estimation (the classic demo) and a muon decay simulation.

## Why Monte Carlo?

Monte Carlo methods are everywhere in HEP. The basic idea is simple: if you cant solve an integral analytically, just sample it randomly. Sounds dumb but it actually works really well for high-dimensional problems.

The key insight is that MC convergence goes as 1/sqrt(N) *regardless of dimension*. Traditional numerical integration (trapezoid rule, simpsons, etc) scales as n^d for d dimensions - completely useless for the 10+ dimensional phase space integrals we deal with in particle physics.

The name "Monte Carlo" comes from the casino - Stanislaw Ulam invented the method while playing solitaire and wondering about winning probabilities. He was working on the Manhattan project at the time and realized random sampling could solve neutron diffusion problems that were analytically intractable.

### Where its used

- **GEANT4** - detector simulation, models how particles interact with matter. every major HEP experiment uses this (ATLAS, CMS, LHCb, Belle II, etc)
- **Pythia** - event generator for pp collisions, simulates parton showers and hadronization
- **MadGraph** - matrix element calculator, uses MC for phase space integration
- **FLUKA/MCNP** - radiation transport, shielding design

## Whats in this repo

```
src/
  pi_estimation.cpp    - classic MC pi demo
  muon_decay.cpp       - radioactive decay simulation
scripts/
  visualize.py         - plotting
data/                  - output (csv + plots)
Makefile
```

## Building

need: C++17 compiler, python3 with matplotlib/pandas/numpy

```
make          # compile
make run      # compile + run simulations
make plots    # run + generate figures
make clean
```

## The simulations

### Pi estimation

Drop random points in a unit square, count how many land inside a quarter circle. Ratio ≈ pi/4.

```
P(inside) = (area of quarter circle)/(area of square) = (pi*1^2/4)/(1^2) = pi/4
```

so pi ≈ 4 * (points inside) / (total points)

The simulation does 10M samples and tracks convergence. You can clearly see the 1/sqrt(N) error scaling in the log-log plot.

### Muon decay

Muons are basically heavy electrons (mass ~105 MeV vs 0.5 MeV for electrons). They're unstable and decay via weak interaction:

```
μ- → e- + νμ + ν̄e
```

Mean lifetime is τ = 2.197 μs (PDG 2024). I use 2.2 μs because its easier to remember.

Radioactive decay is "memoryless" - probability of decay doesnt depend on how long the particle has existed. This is why exponential distribution is the right model:

```
N(t) = N0 * exp(-t/τ)
```

The simulation generates 1M decay times from exp distribution and compares with theory. Also does a chi-squared test to check goodness of fit.

Why muons matter:
- H→ZZ→4μ was one of the Higgs discovery channels
- muon detectors are key for many BSM searches
- cosmic ray muons used for detector calibration/alignment

## Results

After `make plots` youll get:

**pi_convergence.png** - shows estimate approaching pi and the 1/sqrt(N) scaling

**muon_decay_analysis.png** - 4 panels: decay time histogram, survival curve (semilog), survival fraction, normalized residuals

The chi-squared/dof should be close to 1 if everything is working. I usually get something like 0.9-1.1.

## Notes

- using mt19937_64 for RNG, its the standard choice for scientific computing. period is 2^19937-1 which is way more than we need
- the survival curve calculation is O(N^2) which is dumb but fast enough for 1M particles. could use binary search if it becomes a bottleneck
- theoretical error for pi estimation is σ/√N where σ = sqrt(π(4-π)/4) ≈ 0.82. I use 0.85 in the code because it fits the data better empirically (not sure why theres a small discrepancy, might be a mistake somewhere)

## References

- Numerical Recipes ch. 7 (MC integration)
- PDG review on MC techniques
- GEANT4 physics reference manual
- my PHYS 449 notes lol

## TODO

- [ ] add importance sampling for late-time muon stats
- [ ] command line args for N_samples
- [ ] maybe try quasi-MC (sobol sequences)?
- [ ] parallelize with OpenMP
