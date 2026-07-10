#pragma once

#include <string>
#include <vector>

std::vector<std::vector<uint16_t>> splitIntoBuckets(const int& guess, const std::vector<uint16_t>& possibleAnswers);

std::vector<uint16_t> getInitialState();

