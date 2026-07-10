#include "wordDatabase.h"
#include "solver.h"
#include "bucket.h"
#include "pattern.h"
#include "patternTable.h"
#include <iostream>
#include <vector>
#include <numeric>
using namespace std;

int main()
{
    loadWords();
    buildPatternTable();
    vector<uint16_t> state = getInitialState();
    State initialState;
    initialState.remainingAnswers = state;
    setEstimatedTotalNodes(0);
    SolverResult solution = solve(initialState);
    cout << toWord(solution.bestGuess) << " with estimated value: " << solution.expectedCost << endl;
	cout << "Finished" << endl;



/*    cout << getPattern("crane", "slate") << " expected: 20" << endl;
    cout << getPattern("crane", "crane") << " expected: 242" << endl;
    cout << getPattern("crane", "bbbbb") << " expected: 0" << endl;
    cout << getPattern("crane", "enarc") << " expected: 130" << endl;
    cout << getPattern("ddddd", "abcde") << " expected: 6" << endl;
    vector<int> answersIndex(answers.size());
    iota(answersIndex.begin(), answersIndex.end(), 0);
	vector<vector<int>> buckets = splitIntoBuckets(14249, answersIndex);
    cout << guesses[14249] << endl;
    cout << buckets.size() << " buckets." << endl;
    cout << buckets[20].size() << " buckets." << endl;
    cout << answers[buckets[20][0]] << endl;
    cout << buckets[242].size() << " buckets." << endl;
    cout << answers[buckets[242][0]] << endl;*/
    
    return 0;
}