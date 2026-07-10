#pragma once

#include <vector>
#include <string>

extern std::vector<std::string> guesses;
extern std::vector<std::string> answers;

void loadWords();

std::string toWord(uint16_t i);