#include "cashe.h"
#include <vector>
#include <cstdint>

SolverResult solve(const State& state);

double evaluateGuess(int guess, const State& state, double currentBest);

double expectedCost(const std::vector<std::vector<uint16_t>>& buckets);

void maybeReportProgress();

void setEstimatedTotalNodes(uint64_t total);