#include "cashe.h"
#include <vector>
using namespace std;
Cache cache;

bool Cache::contains(const State& state) const {
	return table.find(state) != table.end();
}

SolverResult Cache::get(const State& state) const {
	return table.at(state);
}

void Cache::insert(const State& state, const SolverResult& result) {
	table.insert({ state, result });
}

void Cache::clear() {
	table.clear();
}

inline bool solved(const vector<uint16_t>& state)
{
	return state.size() == 1;
}

bool State::operator==(const State& other) const {
	return remainingAnswers == other.remainingAnswers;
}

size_t StateHash::operator()(const State& state) const {
	size_t hash = 0;
	for (const auto& answer : state.remainingAnswers) {
		hash ^= std::hash<uint16_t>()(answer) + 0x9e3779b9 + (hash << 6) + (hash >> 2);
	}
	return hash;
}