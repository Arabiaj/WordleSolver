#pragma once

#include <vector>
#include <unordered_map>


struct SolverResult
{
    uint16_t bestGuess;
    double expectedCost;
};

struct State
{
    std::vector<uint16_t> remainingAnswers;

    bool operator==(const State& other) const;
};

struct StateHash
{
    size_t operator()(const State& state) const;
};



class Cache
{
public:

    bool contains(const State& state) const;

    SolverResult get(const State& state) const;

    void insert(const State& state,
        const SolverResult& result);

    void clear();

private:

    std::unordered_map<State, SolverResult, StateHash> table;
};

extern Cache cache;