# Makefile for Monte Carlo Simulations
#
# Usage:
#   make          - Build all simulations
#   make run      - Build and run all simulations
#   make plots    - Generate visualization plots
#   make clean    - Remove compiled binaries

CXX = g++
CXXFLAGS = -std=c++17 -O3 -Wall -Wextra
SRCDIR = src
BINDIR = bin
DATADIR = data

# Executables
PI_EST = $(BINDIR)/pi_estimation
MUON = $(BINDIR)/muon_decay

.PHONY: all run plots clean help

all: $(PI_EST) $(MUON)

$(BINDIR):
	mkdir -p $(BINDIR)

$(DATADIR):
	mkdir -p $(DATADIR)

$(PI_EST): $(SRCDIR)/pi_estimation.cpp | $(BINDIR) $(DATADIR)
	$(CXX) $(CXXFLAGS) -o $@ $<

$(MUON): $(SRCDIR)/muon_decay.cpp | $(BINDIR) $(DATADIR)
	$(CXX) $(CXXFLAGS) -o $@ $<

run: all
	@echo "Running Pi Estimation..."
	@echo "========================"
	@./$(PI_EST)
	@echo ""
	@echo "Running Muon Decay Simulation..."
	@echo "================================="
	@./$(MUON)

plots: run
	@echo ""
	@echo "Generating plots..."
	@python3 scripts/visualize.py

clean:
	rm -rf $(BINDIR)
	rm -f $(DATADIR)/*.csv $(DATADIR)/*.png

help:
	@echo "Monte Carlo Simulations"
	@echo ""
	@echo "Targets:"
	@echo "  all     - Compile all simulations (default)"
	@echo "  run     - Compile and run simulations"
	@echo "  plots   - Run simulations and generate plots"
	@echo "  clean   - Remove binaries and output files"
	@echo "  help    - Show this help message"
