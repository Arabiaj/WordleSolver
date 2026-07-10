#include "bucket.h"
#include "patternTable.h"
#include "wordDatabase.h"
#include <vector>
#include <algorithm>
using namespace std;

vector<vector<uint16_t>> splitIntoBuckets(const int& guess, const vector<uint16_t>& possibleAnswers) {
	vector<vector<uint16_t>> buckets(243);
	for (int answerIndex : possibleAnswers) {
		int pattern = lookupPattern(guess, answerIndex);
		buckets[pattern].push_back(answerIndex);
	}
	return buckets;
}
vector<uint16_t> getInitialState() {
	vector<uint16_t> initialState(answers.size());
	for (int i = 0; i < answers.size(); i++) {
		initialState[i] = i;
	}
	return initialState;
}