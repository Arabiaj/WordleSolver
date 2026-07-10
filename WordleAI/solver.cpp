#include "solver.h"
#include "cashe.h"
#include "bucket.h"
#include "wordDatabase.h"

#include <limits>
#include <vector>
#include <atomic>
#include <algorithm>
#include <chrono>
#include <iostream>
using namespace std;

static atomic<uint64_t> nodesVisited{ 0 };
static atomic<uint64_t> cacheHits{ 0 };
static atomic<double> bestObserved{ numeric_limits<double>::infinity() };
static chrono::steady_clock::time_point startTime = chrono::steady_clock::now();
thread_local int recursionDepth = 0;
static chrono::steady_clock::time_point lastReport = startTime;
static atomic<uint64_t> estimatedTotalNodes{ 0 };


SolverResult solve(const State& state)
{
    recursionDepth++;
    nodesVisited.fetch_add(1, memory_order_relaxed);
    maybeReportProgress();

    if (recursionDepth == 1) {
        bestObserved.store(numeric_limits<double>::infinity(), memory_order_relaxed);
    }

    if (cache.contains(state)) { cacheHits.fetch_add(1); recursionDepth--; return cache.get(state); }

    if (state.remainingAnswers.size() == 1)
    {
        SolverResult result;

        result.bestGuess = state.remainingAnswers[0];
        result.expectedCost = 1.0;

        cache.insert(state, result);

        recursionDepth--;
        return result;
    }
    if (state.remainingAnswers.size() == 2)
    {
        SolverResult result;

        result.bestGuess = state.remainingAnswers[0];
        result.expectedCost = 1.5;

        cache.insert(state, result);

        recursionDepth--;
        return result;
    }

    SolverResult best;

    best.expectedCost = numeric_limits<double>::infinity();

    best.bestGuess = 0;

    double currentBest = best.expectedCost;

    vector<char> inRemaining(guesses.size(), 0);
    for (uint16_t g : state.remainingAnswers) {
        if (g < inRemaining.size()) inRemaining[g] = 1;
    }

    for (uint16_t guess : state.remainingAnswers)
    {
        double score = evaluateGuess(guess, state, currentBest);

        if (score < best.expectedCost)
        {
            best.expectedCost = score;
            best.bestGuess = guess;
            currentBest = best.expectedCost;
            double cur = bestObserved.load(memory_order_relaxed);
            if (score < cur)
            {
                bestObserved.store(score, memory_order_relaxed);
            }
        }
    }

    for (size_t guess = 0; guess < guesses.size(); ++guess)
    {
        if (inRemaining[guess]) continue;
        double score = evaluateGuess(static_cast<int>(guess), state, currentBest);

        if (score < best.expectedCost)
        {
            best.expectedCost = score;
            best.bestGuess = static_cast<uint16_t>(guess);
            currentBest = best.expectedCost;
            double cur = bestObserved.load(memory_order_relaxed);
            if (score < cur)
            {
                bestObserved.store(score, memory_order_relaxed);
            }
        }
    }
    cache.insert(state, best);
    
    recursionDepth--;
    return best;
}

double evaluateGuess(int guess, const State& state, double currentBest) {
    auto buckets = splitIntoBuckets(guess, state.remainingAnswers);

    double expected = 1.0;

    int totalAnswers = static_cast<int>(state.remainingAnswers.size());
    double denom = static_cast<double>(totalAnswers);

    for (const auto& bucket : buckets)
    {
        if (bucket.empty())
            continue;
        if (static_cast<int>(bucket.size()) == totalAnswers)
            return numeric_limits<double>::infinity();
        State bucketState;
        bucketState.remainingAnswers = bucket;

        double probability = bucket.size() / denom;

        expected += probability * solve(bucketState).expectedCost;

        if (expected >= currentBest)
            return numeric_limits<double>::infinity();
    }

    return expected;
}

// This bit as well as the relevant variables were ai generated
void maybeReportProgress() {
    auto now = chrono::steady_clock::now();
    auto msSince = chrono::duration_cast<chrono::milliseconds>(now - lastReport).count();

    // Throttle: report at most once per REPORT_MS ms, or every REPORT_NODES nodes
    const int REPORT_MS = 10000;
    const uint64_t REPORT_NODES = 2000000;

    uint64_t nv = nodesVisited.load(memory_order_relaxed);
    if (msSince < REPORT_MS && (nv % REPORT_NODES) != 0) return;

    lastReport = now;
    double elapsed = chrono::duration<double>(now - startTime).count();

    // Compute simple throughput (nodes per second)
    double nodesPerSec = (elapsed > 0.0) ? (nv / elapsed) : 0.0;

    cout << "[progress] nodes=" << nv
        << " cacheHits=" << cacheHits.load()
        << " depth=" << recursionDepth
        << " best=" << bestObserved.load()
        << " rate=" << static_cast<uint64_t>(nodesPerSec) << "/s"
        << " elapsed=" << elapsed << "s";

    uint64_t totalEstimate = estimatedTotalNodes.load(memory_order_relaxed);
    if (totalEstimate > 0 && nodesPerSec > 0.0 && totalEstimate > nv) {
        double secondsLeft = (totalEstimate - nv) / nodesPerSec;
        // Format rough ETA in seconds
        cout << " eta=" << static_cast<uint64_t>(secondsLeft) << "s";
        double pct = (nv * 100.0) / totalEstimate;
        cout << " (" << static_cast<int>(pct) << "%)";
    }

    cout << "\n";
}
void setEstimatedTotalNodes(uint64_t total)
{
    estimatedTotalNodes.store(total, memory_order_relaxed);
}