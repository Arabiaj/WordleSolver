#include "patternTable.h"
#include "wordDatabase.h"
#include "pattern.h"
#include <vector>
#include <iostream>
using namespace std;

vector<vector<uint8_t>> table;


void buildPatternTable() {
	table.resize(guesses.size());
	for (int i = 0; i < guesses.size(); i++) {
		table[i].resize(answers.size());
		for (int j = 0; j < answers.size(); j++) {
			table[i][j] = getPattern(guesses[i], answers[j]);
		}
	}
	cout << "Pattern table built with " << guesses.size() * answers.size() << " references." << endl;
}

int lookupPattern(int guessIndex, int answerIndex) {
	return table[guessIndex][answerIndex];
}