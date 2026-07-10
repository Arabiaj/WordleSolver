#include "wordDatabase.h"
#include <fstream>
#include <iostream>
using namespace std;

vector<string> guesses;
vector<string> answers;
const string guessesFile = "guesses2.txt";
const string answersFile = "answers2.txt";

void loadWords()
{
    ifstream answerText(answersFile);
    string line;

    while (getline(answerText, line)) {
        answers.push_back(line);
    }
	cout << "Loaded " << answers.size() << " answers." << endl;
    answerText.close();

    ifstream guessText(guessesFile);
    while (getline(guessText, line)) {
        guesses.push_back(line);
    }
    cout << "Loaded " << guesses.size() << " guesses." << endl;
    guessText.close();


}

string toWord(uint16_t i)
{
	{
		return guesses[i];
	}
}