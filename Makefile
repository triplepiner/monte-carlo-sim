# Makefile for MC simulations
# usage: make, make run, make plots, make clean

CXX = g++
CXXFLAGS = -std=c++17 -O3 -Wall

# could add -march=native for more speed but then binary wont be portable
# CXXFLAGS += -march=native

SRCDIR = src
BINDIR = bin
DATADIR = data

TARGETS = $(BINDIR)/pi_estimation $(BINDIR)/muon_decay

.PHONY: all run plots clean

all: $(TARGETS)

$(BINDIR):
	mkdir -p $(BINDIR)

$(DATADIR):
	mkdir -p $(DATADIR)

$(BINDIR)/pi_estimation: $(SRCDIR)/pi_estimation.cpp | $(BINDIR) $(DATADIR)
	$(CXX) $(CXXFLAGS) -o $@ $<

$(BINDIR)/muon_decay: $(SRCDIR)/muon_decay.cpp | $(BINDIR) $(DATADIR)
	$(CXX) $(CXXFLAGS) -o $@ $<

run: all
	@echo "=== Pi Estimation ==="
	@./$(BINDIR)/pi_estimation
	@echo ""
	@echo "=== Muon Decay ==="
	@./$(BINDIR)/muon_decay

plots: run
	@echo ""
	@echo "=== Generating plots ==="
	@python3 scripts/visualize.py

clean:
	rm -rf $(BINDIR)
	rm -f $(DATADIR)/*.csv $(DATADIR)/*.png
